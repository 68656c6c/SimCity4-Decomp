# How STLport is set up

This is about the headers our sources use. The library itself (0x9DC720-0x9EEB70) is plain STLport 4.5.3, built from its unmodified
sources and headers by its own makefile with cl 13.00 ([setup.md](setup.md), `tools/build_stlport.py`); nothing below applies to it.

Three headers in `reconstruction/include/stl/` stand before STLport 4.6.0's own on the include path, with its copyright notices and a note
that they are modified. They repeat how the game's STLport was set up, as its code shows:

- `_site_config.h`: containers reach their allocator through `_STLP_alloc_proxy` (`_STLP_NO_MEMBER_TEMPLATE_CLASSES`). STLport 4.5.3 set
  this for every Microsoft compiler; the game has out-of-line copies of the proxy's one-argument `allocate` (0x00933516, 0x009DB998).
  The bodies of the library's globals are compiled in every source (`_STLP_NO_FORCE_INSTANTIATE`): 00894ADF, 00971991 and 0097B670 need it.
- `_alloc.h`: `allocator<T>` calls `__stl_new` and `__stl_delete` directly, and the proxy accepts every allocator with a `rebind` member,
  as the game has allocators of its own.
- `type_traits.h`: `char *` ranges are copied char by char, not with `memmove`, as in the string range constructor at 0x00408420.
  `const char *` ranges (0x00407FA0) and other types keep `memmove`.

Known limits: 009434B7 matched only with the former set-up and is open again (#102). A few sources keep a line of
their own with a comment, for example `_OKToMemCpy` for another type.
