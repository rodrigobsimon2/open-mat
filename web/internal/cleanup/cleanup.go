// Package cleanup expires stale captures and removes files (plan v4,
// section 4). It runs every five minutes and does not depend on the processor.
package cleanup

import (
	"context"
	"errors"
	"path"

	"openmat/web/internal/httpapi"
	"openmat/web/internal/store"
	"openmat/web/internal/supabase"
)

// Files is the Storage and account administration cleanup needs.
type Files interface {
	List(ctx context.Context, bucket, prefix string) ([]supabase.Object, error)
	Remove(ctx context.Context, bucket string, names []string) error
	DeleteUser(ctx context.Context, id string) error
}

const batch = 100

// Report counts what one run did and what is still waiting.
type Report struct{ Purged, Deleted, Accounts, Pending int }

// empty removes a prefix, keeping one folder, and confirms nothing else is left.
func empty(ctx context.Context, files Files, bucket, prefix, keep string) error {
	remaining := func() ([]string, error) {
		objects, err := files.List(ctx, bucket, prefix)
		names := []string{}
		for _, object := range objects {
			if keep == "" || path.Dir(object.Name) != keep {
				names = append(names, object.Name)
			}
		}
		return names, err
	}
	names, err := remaining()
	if err != nil {
		return err
	}
	if err := files.Remove(ctx, bucket, names); err != nil {
		return err
	}
	names, err = remaining()
	if err == nil && len(names) > 0 {
		err = errors.New("files still present after removal")
	}
	return err
}

// Run does one pass. A capture that fails to clean stays for the next run.
func Run(ctx context.Context, db store.Store, files Files) (Report, error) {
	var report Report
	var failures []error
	if err := db.ExpireCaptures(ctx); err != nil {
		return report, err
	}
	due, err := db.PurgeDue(ctx, batch)
	failures = append(failures, err)
	for _, c := range due {
		keep := ""
		if c.Status == "ready" {
			keep = path.Dir(c.ResultPath)
		}
		prefix := c.OwnerID + "/" + c.ID
		err := errors.Join(empty(ctx, files, httpapi.InputBucket, prefix, ""),
			empty(ctx, files, httpapi.OutputBucket, prefix, keep))
		if err == nil {
			err = db.MarkPurged(ctx, c.ID)
		}
		if err != nil {
			report.Pending++
			failures = append(failures, err)
			continue
		}
		report.Purged++
	}
	deleting, err := db.Deleting(ctx, batch)
	failures = append(failures, err)
	for _, c := range deleting {
		prefix := c.OwnerID + "/" + c.ID
		err := errors.Join(empty(ctx, files, httpapi.InputBucket, prefix, ""),
			empty(ctx, files, httpapi.OutputBucket, prefix, ""))
		if err == nil {
			err = db.DropCapture(ctx, c.ID)
		}
		if err != nil {
			report.Pending++
			failures = append(failures, err)
			continue
		}
		report.Deleted++
	}
	failures = append(failures, db.DropOldPairings(ctx))
	accounts, err := db.EmptyDeletingAccounts(ctx)
	failures = append(failures, err)
	for _, id := range accounts {
		if err := files.DeleteUser(ctx, id); err != nil {
			failures = append(failures, err)
			continue
		}
		report.Accounts++
	}
	return report, errors.Join(failures...)
}
