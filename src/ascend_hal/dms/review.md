# Review

Session-based review completed with concrete findings.

## Findings

1. High: cached UB device info is published before initialization is complete, so concurrent readers can observe partially initialized state.
   - File: `ub/dms_ub_info.c`

2. High: fault-event subscription teardown cancels a detached worker but does not reliably reset running state, so later subscriptions can fail spuriously.
   - File: `fault/dms_fault.c`

3. Medium: `dev_id > DMS_MAX_DEV_NUM` is the wrong upper-bound check; `dev_id == DMS_MAX_DEV_NUM` is incorrectly accepted.
   - File: `ub/dms_ub_info.c`

4. Medium: a child process overwrites an inherited device fd after `fork()` instead of closing it first.
   - File: `common/dms_user_common.c`

## Residual Risk

This was a partial review focused on shared-state and thread-lifecycle hotspots.
