# Review

Session-based review completed with concrete findings.

## Findings

1. High: `create_shr_mem_fd()` ignores `ftruncate()` failure and still publishes the memfd, which can turn sizing failures into later attach-time faults.
   - File: `dc/share_fd_adp/grp_mng.c`

2. High: `recv_shared_info()` trusts ancillary socket data without validating SCM_RIGHTS metadata or truncation state, so malformed control messages can install a garbage fd.
   - File: `dc/share_fd_adp/grp_mng.c`

3. High: pool remap teardown uses the new pool size in `munmap()`, not the old mapping size.
   - File: `dc/share_fd_adp/buff_mng.c`

4. Medium: address-to-offset helpers accept arbitrary pointers without checking initialization or mapped range membership.
   - Files: `dc/share_fd_adp/buff_mng.c`, `dc/comm/drv_buff_maintain.c`

5. Medium: stale socket cleanup uses bare entry names instead of `dir_path/entry`, so cleanup likely misses real socket files unless CWD matches the target directory.
   - File: `dc/share_fd_adp/grp_mng.c`

6. Medium: several property ioctl wrappers call `strlen(prop_name)` without validating that `prop_name` is non-null.
   - File: `dc/ascend_hal_base/buff_manage_kernel_api.c`

## Residual Risk

This was a partial review. Remaining risk is highest in recycle-thread lifecycle, detach symmetry, and error-unwind paths.
