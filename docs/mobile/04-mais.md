# Milestone: `M5 - Mobile readiness on Android phones`

Repository: `etib-corp/mais`
Milestone: [M5 - Mobile readiness on Android phones](https://github.com/etib-corp/mais/milestone/5) (number 5)
Total: 1 existing issue + 1 new, **≈ 2.5 person-days**. Both are in the
milestone.

Goal: the host owns where Python lives, so an application can ship its own
interpreter and standard library inside an APK (or next to a binary) without
reaching for process-wide environment variables.

Everything else about phones already works: `mais` is platform-agnostic C++,
`pybind11` embeds fine on `arm64-v8a` with the python.org Android package, and
the application already packages the standard library. This milestone closes
the one API gap and writes the contract down.

---

## M1 — `feat: let the host give the Python home to ScriptRuntime`

- Labels: `enhancement`
- Depends on: none
- Estimate: 2 d
- **Existing:** [#39](https://github.com/etib-corp/mais/issues/39) — attached to the
  milestone as is, no body change needed.

Why it is on the mobile critical path: the application currently calls
`setenv("PYTHONHOME", ...)` before `initialize()`
(`platforms/android/app/cpp/main.cpp`, marked as a workaround for this
issue). That is process-wide state set behind the API, it breaks if the
runtime moves to an isolated `PyConfig`, and it is the kind of thing a phone
build must not depend on.

The issue already proposes `ScriptRuntime::initialize(const RuntimeOptions &)`
with `pythonHome`, applied to `PyConfig::home` before
`Py_InitializeFromConfig`, keeping `mais` free of platform knowledge.

---

## M2 — `docs: document embedding on Android from an APK`

- Labels: `documentation`
- Depends on: M1
- Estimate: 0.5 d
- [#45](https://github.com/etib-corp/mais/issues/45)

**Body**

```markdown
## Context

`docs/HOST_INTEGRATION.md` and `docs/SCRIPT_PACKAGING.md` describe a desktop
host: Python comes from the machine, `sys.path` points at script directories,
and the current working directory is usable. An Android host has none of
that: the interpreter is a `libpython3.*.so` inside the APK, the standard
library must be copied to the application's private directory before start,
`TMPDIR` is set only from API 33, and there is no writable working directory.

The application does this by hand today
(`platforms/android/app/cpp/main.cpp`, `preparePythonFiles`), with `setenv`
calls documented as a workaround for #39.

## Proofs

- `docs/HOST_INTEGRATION.md` — no mention of Android, `PYTHONHOME` or
  `TMPDIR`.
- `platforms/android/app/cpp/main.cpp` in getting-started — the three steps
  (copy the assets, `PYTHONHOME`, `TMPDIR`) plus the
  `https://github.com/etib-corp/mais/issues/39` workaround comment.

## Ways to fix

Add an "Android and mobile hosts" section to `docs/HOST_INTEGRATION.md`
covering: shipping `libpython` and the standard library as APK assets, the
first-run copy and how to stamp it, `RuntimeOptions::pythonHome` (M1),
`TMPDIR`, the absence of a writable cwd, the logcat tags the runtime prints
to, and the failure policy a host should use when the interpreter cannot
start (keep running without scripts). Link getting-started as the reference
implementation.
```

---

## Out of scope for this milestone (follow-ups)

- iOS: a Python-for-iOS embedding path and its build rules.
- Startup and RSS budgets on low-end phones (measure with the application
  first, then decide whether the runtime changes).
- A worker-thread dispatch model (#16).

## Applying later

```sh
gh api repos/etib-corp/mais/milestones \
  -f title='M5 - Mobile readiness on Android phones' \
  -f description='Runtime embedding that works from an APK: host-supplied Python home and the mobile contract.' \
  -f state=open
# attach the existing issue:
gh issue edit 39 --repo etib-corp/mais --milestone 'M5 - Mobile readiness on Android phones'
# create the new one:
gh issue create --repo etib-corp/mais \
  --title 'docs: document embedding on Android from an APK' \
  --label documentation --milestone 'M5 - Mobile readiness on Android phones' --body-file /tmp/body.md
```
