---
name: unreal-feature-docs
description: Create, update or verify repository documentation for Unreal features, gameplay scenarios, ownership, invariants and entry points when documentation work is requested.
---

# Feature documentation

Follow the repository's existing language, location, template and indexing rules. For a new feature page use the [starter](assets/feature.md) only when no local template fits. Do not create documentation for ordinary development tasks without a documentation request.

1. Read existing feature pages, related vocabulary and local instructions. Trace representative scenarios across code, BP defaults, data assets, configs and tests. Identify the owner and boundaries with adjacent features.
2. Establish intent from the request and accepted decisions. Ask about unresolved product meaning only when it changes the document. Label intended behavior separately from what is verified. Preserve established terminology. Report discrepancies between design and implementation.
3. Write concise user-visible scenarios, responsibilities, invariants, data sources and entry points. Link symbols or stable relative paths rather than transient line numbers or local machine paths. Explain exceptions and failure paths. Avoid duplicating API reference lists and tuning values.
4. Verify each claim against the actual implementation. Look for counterexamples, other writers, defaults overridden by content, network roles and unavailable evidence. Check relative links and the existing index. Update affected sections and index entries in scope. Keep unrelated text intact.
5. Summarize meaningful changes, unresolved questions and verification gaps. Keep external publication and unrelated instruction changes outside the task unless requested.
