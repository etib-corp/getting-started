# Milestone: `Mobile Readiness - Evan`

Repository: `etib-corp/evan`
Milestone: [Mobile Readiness - Evan](https://github.com/etib-corp/evan/milestone/5) (number 5)
Total: 8 entries (1 existing epic + 7 new), **≈ 21.5 person-days**.
All entries below are filed; the numbers are the created issues.

Goal: evan can open a Vulkan surface on an `ANativeWindow` from
`android_native_app_glue`, present frames, survive lifecycle and rotation, and
deliver touch and key input as `utility::event` events — with exactly one
backend selected, as today.

Existing entry to attach unchanged:

| # | Issue | Role |
| --- | --- | --- |
| E0 | [#201](https://github.com/etib-corp/evan/issues/201) `feat: add an Android phone/tablet (non-XR) Vulkan platform and backend` | Epic. Covers the option pairing and the overall design; E2–E5 are attached as its sub-issues. |

---

## E1 — `build: allow BUILD_FOR_ANDROID with a windowed backend`

- Labels: `build`, `build-ci`
- Depends on: none
- Estimate: 1.5 d
- [#202](https://github.com/etib-corp/evan/issues/202)

**Body**

```markdown
## Context

Enabling `BUILD_FOR_ANDROID` today only makes sense with `BUILD_FOR_OPENXR`:
the option validation accepts one platform and one backend independently, but
`cmake/Sources.cmake` has no Android platform under a non-XR backend, so
`-DBUILD_FOR_ANDROID=ON -DBUILD_FOR_GLFW=ON` configures and then builds no
platform implementation.

Revision: `v2026.4.7` (pinned by getting-started).

## Proofs

- `<repo>/CMakeLists.txt`: exactly one of `BUILD_FOR_ANDROID`,
  `BUILD_FOR_LINUX`, `BUILD_FOR_WINDOWS`, `BUILD_FOR_MACOS`, and exactly one
  of `BUILD_FOR_GLFW`, `BUILD_FOR_OPENXR`.
- `<repo>/cmake/Sources.cmake:50` — `EVAN_SOURCES_OPENXR_ANDROID` is the only
  Android platform list; `EVAN_SOURCES_GLFW` contains Linux, macOS and
  Windows platform files only.
- `<repo>/cmake/ConfigAndroid.cmake` — `XR_USE_PLATFORM_ANDROID` is gated on
  `BUILD_FOR_OPENXR`.

Expected: a supported `BUILD_FOR_ANDROID` + windowed backend pair. Actual: an
accepted but empty configuration.

## Ways to fix

Introduce a third backend for a native window (name to decide:
`BUILD_FOR_ANDROID_SURFACE`, `BUILD_FOR_NATIVE_WINDOW`), with its own sources
list and its own validation arm, so Android + OpenXR keeps working untouched.
Update the configure-time matrix check, `cmake/ConfigAndroid.cmake`, the CI
job list, and the platform table in the README. Add a CI configure job for the
new pair that builds `arm64-v8a` only (no device needed).
```

---

## E2 — `feat(platform): Android windowed platform over android_native_app_glue`

- Labels: `enhancement`, `architecture`
- Depends on: E1
- Estimate: 6 d
- [#203](https://github.com/etib-corp/evan/issues/203); sub-issue of #201

**Body**

```markdown
## Context

`IPlatform` (`headers/evan/IPlatform.hpp`) requires an implementation that
owns the window, the device backend and the swapchain context. On Android the
window and the lifecycle come from `android_native_app_glue`; on a headset
they come from OpenXR. No implementation exists for the windowed case.

Models to follow: `sources/glfw/platform/MacOsDesktopPlatform.cpp` (89 lines)
and `sources/openxr/platform/AndroidXrPlatform.cpp` (222 lines).

## Proofs

- `headers/evan/IPlatform.hpp` — pure virtual `shouldClose`,
  `pollEvents(ADeviceBackend&)`, `createDeviceBackend`,
  `createSwapchainContext(const DeviceContext&)`.
- `<repo>/cmake/Sources.cmake:50-52` — the only Android platform file is the
  OpenXR one.
- `headers/evan/openxr/platform/AndroidXrPlatform.hpp:73-100` — `AndroidAppState`
  with `_resumed`/`_paused`, the lifecycle flags the hosts already rely on;
  `AndroidPlatformData` (`:40`) is the shape a windowed platform should mirror.

## Ways to fix

Add `sources/android/platform/AndroidNativePlatform.{hpp,cpp}` exposing an
`AndroidPlatformData` mirroring the XR one (`applicationVM`,
`applicationActivity`, `androidApp`), and handle at least:
`APP_CMD_INIT_WINDOW`, `APP_CMD_TERM_WINDOW`, `APP_CMD_WINDOW_RESIZED`,
`APP_CMD_CONTENT_RECT_CHANGED`, `APP_CMD_GAINED_FOCUS`,
`APP_CMD_LOST_FOCUS`, `APP_CMD_RESUME`, `APP_CMD_PAUSE`,
`APP_CMD_INPUT_CHANGED`, `APP_CMD_DESTROY`.
`shouldClose()` returns `androidApp->destroyRequested != 0`; `pollEvents()`
returns nothing until E5 lands. Keep the class free of OpenXR headers so a
windowed build never links `libopenxr_loader.so`.
```

---

## E3 — `feat(swapchain): Android swapchain context and images`

- Labels: `enhancement`, `vulkan`
- Depends on: E2
- Estimate: 6 d
- [#204](https://github.com/etib-corp/evan/issues/204); sub-issue of #201

**Body**

```markdown
## Context

The renderer is written against `ASwapchainContext`/`ASwapchainImage`
abstractions with a desktop implementation
(`sources/glfw/DesktopSwapchainContext.cpp`, 174 lines,
`DesktopSwapchainImage.cpp`, 372 lines) and an OpenXR one
(`sources/openxr/XrSwapchainContext.cpp`, 599 lines). Android has none.

## Proofs

- `cmake/ConfigAndroid.cmake` already defines `VK_USE_PLATFORM_ANDROID_KHR`
  for every Android build, so the surface entry points are available.
- `ANativeWindow` appears once in the whole project, as a field of
  `AndroidAppState` (`headers/evan/openxr/platform/AndroidXrPlatform.hpp:81`);
  no translation unit calls `vkCreateAndroidSurfaceKHR`.

## Ways to fix

- Create the surface with `vkCreateAndroidSurfaceKHR` from the
  `ANativeWindow` of `APP_CMD_INIT_WINDOW`; destroy it on `APP_CMD_TERM_WINDOW`.
- Query `vkGetPhysicalDeviceSurfaceCapabilitiesKHR` for the extent and
  `minImageCount`; choose a supported format from
  `vkGetPhysicalDeviceSurfaceFormatsKHR` (`R8G8B8A8_UNORM`/`B8G8R8A8_SRGB`
  family, as the other backends do) and `VK_PRESENT_MODE_FIFO_KHR`, which is
  the only mode guaranteed present.
- Recreate the swapchain on `VK_ERROR_OUT_OF_DATE_KHR`,
  `VK_ERROR_SUBOPTIMAL_KHR`, resize and rotation; keep the old one alive until
  the device is idle, as the desktop path does.
- Expose the chosen extent so `Engine::getView()` can size its `ViewSet`
  (E5).
- Unit-test the format/present-mode selection as a pure function (E6).
```

---

## E4 — `feat(input): deliver touch and key events from AInputQueue`

- Labels: `enhancement`, `api`
- Depends on: E2, U1 (`utility` pointer event) or the documented mouse mapping
- Estimate: 4 d
- [#205](https://github.com/etib-corp/evan/issues/205); sub-issue of #201

**Body**

```markdown
## Context

`IPlatform::pollEvents()` is the only input source of a session
(`sources/Engine.cpp` feeds the result to guillaume through the engine
callback). On Android the events arrive on `android_app->inputQueue` as
`AInputEvent` structures; nothing reads them today.

## Proofs

- `grep -rn "AInputQueue\|AInputEvent" sources headers` returns nothing.
- `sources/glfw/IDesktopPlatform.cpp` converts GLFW callbacks to
  `utility::event` values; the Android path has no equivalent.

## Ways to fix

Attach to `android_app->inputQueue` (delivered with `APP_CMD_INPUT_CHANGED`),
drain `AInputQueue_getEvent`/`preFinishEvent`/`finishEvent` in
`pollEvents()`, and translate:
- `AINPUT_EVENT_TYPE_MOTION`: `AMotionEvent_getActionMasked`,
  `getPointerCount`, `getPointerId`, `getX`/`getY` (already in surface
  pixels) into the pointer event of `utility` (U1) or into
  `MouseButtonEvent`/`MouseMotionEvent` if that mapping is chosen;
- `AMOTION_EVENT_ACTION_CANCEL` on focus loss, so guillaume can drop pressed
  state;
- `AINPUT_EVENT_TYPE_KEY`: `AKeyEvent_getKeyCode`/`getAction`, mapping
  `AKEYCODE_BACK` to the Escape-equivalent the host uses, and
  `AKEYCODE_DPAD_*`/`AKEYCODE_ENTER` to the existing keyboard event;
- multi-touch: keep one event per pointer with its identifier, not one
  synthetic mouse.
Return the events from `pollEvents()` in the order they arrived; document the
coordinate space (surface pixels, origin top-left) next to the conversion.
```

---

## E5 — `feat(view): size the ViewSet from the Android window`

- Labels: `enhancement`, `vulkan`
- Depends on: E3
- Estimate: 1.5 d
- [#206](https://github.com/etib-corp/evan/issues/206); sub-issue of #201

**Body**

```markdown
## Context

guillaume hit-tests through `utility::Engine::getView().viewPointToRay()`
(`sources/Engine.cpp:665`), and the view comes from the swapchain context
(`ASwapchainContext::getViewSet`). A phone view needs a perspective built from
the window, not from a runtime's per-eye projections.

## Proofs

- `sources/Engine.cpp:347-380` builds the view from the swapchain context,
  including the multiview average on XR.
- `headers/utility/graphic/view.hpp` already provides
  `setPerspective(verticalFovRadians, aspectRatio)` and
  `viewPointToRay(position)`; no evan code calls `setPerspective` on Android.

## Ways to fix

In the Android swapchain context, build one `ViewF` with
`utility::graphic::ViewF::setPerspective(fovY, width/height)` from the extent
of E3, update it whenever the extent changes (rotation, resize, split-screen),
and keep `viewPointToRay` consistent with the touch coordinates of E4. Pick
and document a vertical field of view (60° is the desktop default family) and
leave the camera pose to the application, as the desktop platform does.
```

---

## E6 — `refactor(platform): share the Android cache directory between Android platforms`

- Labels: `enhancement`, `build`
- Depends on: none
- Estimate: 0.5 d
- [#207](https://github.com/etib-corp/evan/issues/207)

**Body**

```markdown
## Context

`getAndroidCacheDirectory()` is a static helper inside
`sources/openxr/platform/AndroidXrPlatform.cpp:92` and is used only by that
file to implement `IPlatform::getPipelineCachePath()`. A second Android
platform cannot use it without duplicating JNI code.

## Proofs

- `sources/openxr/platform/AndroidXrPlatform.cpp:92` — definition;
  `:217` — the only call, in `getPipelineCachePath()`.
- `headers/evan/IPlatform.hpp` documents the cache path contract
  (`EVAN_PIPELINE_CACHE_DISABLE`, `EVAN_PIPELINE_CACHE_DIR`, empty path when
  there is no writable location).

## Ways to fix

Move the helper to a shared Android translation unit (for example
`sources/android/AndroidCacheDirectory.{hpp,cpp}`) with no OpenXR dependency,
keep the same behaviour (`filesDir`/`cacheDir` from the activity), and unit-
test the pure path-composition part. The XR platform keeps its override and
delegates to the shared helper.
```

---

## E7 — `test(platform): cover the Android swapchain policy and document the device matrix`

- Labels: `testing`, `documentation`
- Depends on: E3
- Estimate: 2 d
- [#208](https://github.com/etib-corp/evan/issues/208)

**Body**

```markdown
## Context

Android has no tests today: CI only builds the APK, and the test suite runs on
the three desktop systems (`docs/TESTING.md:51-61`). The new platform must not
increase that gap.

## Proofs

- `docs/TESTING.md:57` — "Android has no tests. `build.yml` passes
  `BUILD_TESTING=OFF` for the Android job, and CI has no device or emulator to
  run an APK on."
- The Android CI job in `.github/workflows/build.yml` uploads the APK and
  inspects its contents, so an APK-content assertion is already the pattern.

## Ways to fix

- Extract the swapchain format/present-mode/extent decision into pure
  functions and cover them with ordinary unit tests built on the host (no
  device, no Vulkan device needed).
- Add an APK assertion once the application links the windowed build: no
  `libopenxr_loader.so`, presence of the new native library.
- Write the manual device procedure in `docs/TESTING.md`: at least one Adreno
  and one Mali device, API 29/31/34, portrait and landscape, rotate during a
  frame, background/foreground for 5 minutes, resume after process death.
- State explicitly that no automated Vulkan-on-phone test exists, so the
  limitation is visible rather than assumed.
```

---

## Applying later

```sh
gh api repos/etib-corp/evan/milestones \
  -f title='Mobile Readiness - Evan' \
  -f description='Windowed Android platform so a phone is a first-class target.' \
  -f state=open
# then, for each of E1..E7, with the body above in /tmp/body.md:
gh issue create --repo etib-corp/evan --title '<title>' --label enhancement,vulkan \
  --milestone 'Mobile Readiness - Evan' --body-file /tmp/body.md
```
