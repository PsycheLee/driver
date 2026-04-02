# Review

Session-based review completed with concrete findings.

## Findings

1. High: version parsing copies external data using `get_info->data_len` as the destination size, then treats the buffer as a C string without proving NUL termination.
   - File: `dsmi/dsmi_common/dsmi_common_interface.c`

2. High: shared HDC session state is updated under a mutex in some paths but read without that mutex in the receive thread fallback path.
   - File: `prof/comm/hdc/prof_hdc_comm.c`

3. Medium: custom-sign flag setting accepts truncated inputs smaller than `sizeof(unsigned int)` and silently interprets them as valid values.
   - File: `dsmi/dsmi_common/dsmi_common_interface.c`

## Residual Risk

This was a partial review. Message-slicing, DSMI config handling, and monitor paths still carry residual risk.
