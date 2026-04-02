# Review

Session-based review completed with concrete findings.

## Findings

1. High: a device handle from `urma_get_device_list()` is returned after the list is freed, which may hand out a dangling pointer depending on URMA lifetime rules.
   - File: `ascend_urma_adapt/ascend_urma_dev.c`

2. High: segment range arithmetic uses unchecked `start + size` / `start + size - 1`, which can overflow or underflow and corrupt overlap logic.
   - File: `ascend_urma_adapt/ascend_urma_seg.c`

3. Medium: atomic state is zeroed by `calloc()` and then used without explicit `atomic_init()`.
   - File: `ascend_urma_adapt/ascend_urma_seg.c`

4. Medium: several public entry points dereference caller pointers without null validation.
   - Files: `ascend_urma_adapt/ascend_urma_seg.c`, `ascend_urma_adapt/ascend_urma_token.c`

5. Medium: token release decrements `acquired_num` unconditionally, so double release can underflow the counter and leave the token permanently busy.
   - File: `ascend_urma_adapt/ascend_urma_token.c`

## Residual Risk

This was a partial review. Additional teardown-path issues may still exist.
