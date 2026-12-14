// Package ui holds the built phone pages: templates and the files of dist/.
package ui

import "embed"

//go:embed templates all:dist
var Files embed.FS
