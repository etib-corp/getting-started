# Milestone: `Mobile Readiness - Android phone`

Repository: `etib-corp/getting-started`
Milestone title to create: `Mobile Readiness - Android phone`
Description: `Phone host, touch wiring and a phone-sized sample, next to the Quest build.`
Total: 6 new issues, **≈ 20 person-days**.

Goal: `./gradlew assemblePhoneDebug` produces an APK that runs the existing
application on a phone, driven by touch, with the gallery readable on a narrow
screen, and `scripts/app.py` running unchanged.

Approach: keep one Gradle project and one copy of `src/`, `scripts/` and the
Python machinery; add a `quest` and a `phone` product flavor so the two
native builds and manifests differ only where they must.

---

## A1 — `feat(android): add a phone flavor, host and manifest next to the Quest one`

- Labels: `enhancement`
- Depends on: evan E1 + E2 (windowed backend exists)
- Estimate: 5 d
- New issue

**Body**

```markdown
## Context

The only Android host is the OpenXR one: `cmake/Dependencies.cmake` forces
`BUILD_FOR_OPENXR` + `BUILD_FOR_ANDROID` for every Android configure, the
manifest marks a VR application, and `platforms/android/app/cpp/main.cpp`
builds `evan::AndroidXrPlatform`. None of that can open a window on a phone.

## Proofs

- `cmake/Dependencies.cmake` — `if(CMAKE_SYSTEM_NAME STREQUAL "Android")` sets
  both Android options; no way to choose a windowed backend.
- `platforms/android/app/AndroidManifest.xml` —
  `android.hardware.vr.headtracking` (required), `com.oculus.intent.category.VR`,
  `android:screenOrientation="landscape"`, `android:hasCode="false"`.
- `platforms/android/app/build.gradle.kts` — one `defaultConfig`
  (`minSdk = 32`, `arm64-v8a`), one `externalNativeBuild`, one manifest.
- `platforms/android/app/cpp/CMakeLists.txt` — links `evan` and
  `native_app_glue` and defines the entry point for the XR host.

## Ways to fix

- Add `flavorDimensions += "device"` with `quest` and `phone` flavors, each
  with its own `src/<flavor>/AndroidManifest.xml`, `applicationIdSuffix`
  (`.phone`) and `android.app.lib_name`.
- Make `cmake/Dependencies.cmake` take the backend from a variable the flavor
  passes (`-DAPP_ANDROID_BACKEND=windowed|openxr`), defaulting to the current
  behaviour for the Quest flavor.
- Phone manifest: no VR feature or category, `screenOrientation` unspecified,
  `resizeableActivity`, `configChanges` extended with
  `density|smallestScreenSize|screenLayout`, edge-to-edge theme.
- `minSdk` per flavor: keep 32 for Quest, choose the phone floor (29+ for
  Vulkan 1.1) after checking real devices.
- Phone host `app/cpp/main.cpp`: create the windowed evan platform from the
  `ANativeWindow` of `APP_CMD_INIT_WINDOW`, forward the lifecycle, keep the
  same session order as the Quest host (Python, `configure`, engine, scenes,
  `on_start`, frames, `on_shutdown`) and the same fallback when Python fails.
- IME: `android:hasCode="false"` cannot raise the soft keyboard from a native
  activity. Add a minimal Java/Kotlin shim (a hidden `EditText` +
  `InputMethodManager`) implementing `utility::Engine::requestTextInput` (U3),
  and set `hasCode="true"`. Document why the project now has one Java/Kotlin
  file.
```

---

## A2 — `feat(android): wire pointer input and mobile engine settings into the phone host`

- Labels: `enhancement`
- Depends on: A1, evan E4, guillaume G1
- Estimate: 2 d
- New issue

**Body**

```markdown
## Context

The phone host must hand evan's events to guillaume and stop the desktop
camera controls from stealing a drag. The desktop host already shows the two
engine settings that matter (`setTargetFps`,
`setShouldCaptureViewportInput` in `platforms/desktop/main.cpp:334-336`), and
the Android host currently ignores `Settings` because a headset has no
window.

## Proofs

- `platforms/android/app/cpp/main.cpp` — `configure()` validates the script's
  proposal, then comments that the window settings are unused.
- `src/scripting/Services.hpp` — `Settings::cameraControls` is documented as
  W/A/S/D and right-button drag; on a phone it must default to false.
- `src/Frame.cpp` — `writeDefaultStatus()` is the fallback the phone host must
  keep when the script fails.

## Ways to fix

- Adapt the Android host loop to the windowed platform: poll events, drive
  `application.routine()`, present, and keep running when the script fails.
- Apply the settings that make sense on a phone: `cameraControls` off unless
  the script asks otherwise, `targetFps`/`msaaSamples` honoured, window title
  ignored.
- Map the back key or gesture to the Escape-equivalent guillaume uses (G3).
- Nothing extra for touch if evan E4 and guillaume G1 are in: confirm with a
  device test that tap, drag and fling work on the Home scene and one list
  page.
```

---

## A3 — `feat(ui): make Home and the gallery usable on a phone-sized screen`

- Labels: `enhancement`
- Depends on: guillaume G5
- Estimate: 8 d
- New issue

**Body**

```markdown
## Context

The sample is laid out for a desktop panel and a headset: rows with fixed
widths, a 32 px padding column, a 480-wide navigation bar, no scrolling on
long pages. On a 360 dp-wide phone most of it is cropped or tiny.

## Proofs

- `src/scenes/HomeScene.cpp` — root column, `setSpacing(20)`,
  `setPadding(32)`, `setBorderRadius(28)`, no scroll container.
- `src/scenes/gallery/NavigationPage.cpp:64` — `.withFixedWidth(480.0f)`.
- `src/scenes/gallery/ContainersPage.cpp:66,73`, `ThemePage.cpp:134` —
  fixed 72-unit boxes.
- `src/scenes/gallery/Page.cpp` — rows built as horizontal by default;
  `beginRow()`/`endRow()` are used by every page.

## Ways to fix

- Add a narrow-screen rule to `Page::beginRow()` and to the Home column:
  stack rows vertically below a breakpoint, cap page width, and let each page
  scroll.
- Replace fixed widths with relative or maximum widths where the value was
  only there to fit a desktop panel (480 nav, 72 swatches); keep icon sizes
  but scale them with density.
- Make the Home column a scroll container so a short screen still reaches the
  gallery and theme buttons.
- Check the 11 gallery pages on 360×800 and in landscape; fix the ones that
  overflow (lists, text, navigation, drawer).
- Update `GETTING_STARTED_PAGE` behaviour only if the page order changes (it
  should not).
```

---

## A4 — `feat(scripting): expose density, orientation and safe areas to the script`

- Labels: `enhancement`
- Depends on: A1
- Estimate: 2 d
- New issue

**Body**

```markdown
## Context

A phone host knows the display density, the orientation and the safe-area
insets; scripts and the UI need them, and the binding surface only has window
title, size, frame rate, MSAA and camera controls.

## Proofs

- `src/scripting/Services.hpp` — `Settings` has `windowTitle`, `width`,
  `height`, `targetFps`, `msaaSamples`, `cameraControls`; `validate()` checks
  ranges.
- `src/scripting/Scripting.cpp` — `settingsArgument()` builds the `host`
  module settings object; `tests/ScriptingTest.cpp` and
  `tests/scripts/fixture.py` assert the current fields.
- The repository rule: a binding change updates both test files.

## Ways to fix

- Extend `Settings` with `densityScale` (float), `orientation`
  (`portrait|landscape|any`), and `safeArea` (four floats, dp), with defaults
  that leave desktop and Quest behaviour identical.
- Validate the new fields in `validate()` (density 0.75-4, non-negative
  insets, known orientation values) and fill them in the phone host from the
  `AConfiguration` and the window insets.
- Bind them in `settingsArgument()`, add them to `tests/scripts/fixture.py`,
  and assert them in `tests/ScriptingTest.cpp`.
- Document the fields in `scripts/app.py` next to the existing settings.
```

---

## A5 — `ci: build and inspect the phone APK`

- Labels: `enhancement`
- Depends on: A1
- Estimate: 1.5 d
- New issue

**Body**

```markdown
## Context

The Android CI job builds one APK and checks its contents
(`.github/workflows/build.yml`, job `android`). A phone APK must be built on
every change too, and its contents prove it is not the Quest build.

## Proofs

- `.github/workflows/build.yml` — `./gradlew assembleDebug` then an
  `unzip -l` assertion list including `lib/arm64-v8a/libopenxr_loader.so`.
- The desktop jobs run `ctest`; Android has no tests and no device, so the
  APK check is the only automated gate.

## Ways to fix

- Build both flavors (or a matrix over them) with `assembleQuestDebug` and
  `assemblePhoneDebug`.
- Assert the phone APK: the new native library is present, no
  `libopenxr_loader.so`, `libpython3.*.so`, the Python stdlib and script
  manifests, shaders and fonts are present — the same list as today, minus
  OpenXR.
- Upload both APKs as artifacts and keep the job time bounded (Gradle cache).
- Note in the workflow that a device run is still manual (link the procedure
  in `docs/TESTING.md` from evan E7).
```

---

## A6 — `docs: document the phone build next to the Quest one`

- Labels: `documentation`
- Depends on: A1–A5
- Estimate: 1.5 d
- New issue

**Body**

```markdown
## Context

Every document in the repository says the Android build is for Meta
headsets, which stops being true with the phone flavor.

## Proofs

- `README.md` — "It runs on desktop (macOS, Linux, Windows) and on Meta
  headsets (Android, OpenXR)".
- `docs/evan.md` — "the **OpenXR backend** on Android for Meta headsets".
- `platforms/android/README.md` — title "Android application (Meta headsets)",
  requirements mention a headset in developer mode.
- `AGENTS.md` — the "Where things go" section describes
  `platforms/android/` as the OpenXR host only.
- `scripts/app.py` — the docstring says "on a headset" for the settings that
  the phone host now uses.

## Ways to fix

Update all five to a three-target matrix (desktop, Quest, phone): how to
build and install each flavor, what differs (backend, manifest, settings,
IME), the phone requirements (device in developer mode, Vulkan 1.1), the
differences a script sees (`density_scale`, `orientation`, `safe_area`), and
the manual device checks to run before merging. Add the phone command to the
root README quickstart.

```

---

## Out of scope for this milestone (follow-ups)

- Play Store release: signing, AAB, 16 KB page-size validation of
  `libpython`, listing, data-safety form.
- TalkBack bridge for guillaume's `Accessibility` components.
- Startup/RSS budgets and a device matrix in CI.
- Any product screen beyond the existing sample.

## Applying later

```sh
gh api repos/etib-corp/getting-started/milestones \
  -f title='Mobile Readiness - Android phone' \
  -f description='Phone host, touch wiring and a phone-sized sample, next to the Quest build.' \
  -f state=open
gh issue create --repo etib-corp/getting-started \
  --title 'feat(android): add a phone flavor, host and manifest next to the Quest one' \
  --label enhancement --milestone 'Mobile Readiness - Android phone' --body-file /tmp/body.md
```
