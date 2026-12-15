"""Why a scan cannot be used. On its own so the worker need not load the pipeline."""


class ScanError(Exception):
    """A short code the player sees, such as INVALID_POSE or LOW_COVERAGE."""
