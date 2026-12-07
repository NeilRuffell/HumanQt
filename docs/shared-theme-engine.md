# Shared application-style engine

## Decision

Maintain one Breeze-derived codebase and expose independently selectable Qt style keys (HumanQt and, when ready, AmbianceQt). Keep the existing HumanQt key, configuration and Qt Quick integration compatible. A style instance owns its renderer; do not use mutable global theme selection. Scope is application styling only, not Plasma panels or window decorations.

## Stage 1: establish a behavior-preserving seam

`ThemeRenderer` is the internal painting contract. `HumanRenderer` delegates to existing Human painting functions without modifying their visual algorithms. The primitive and control dispatch and menu/toolbar backgrounds now pass through the seam. All other Human-specific call sites, helper algorithms, metrics, palette policy, Qt Quick components and configuration are still unchanged. There is deliberately no advertised Ambiance style yet.

## Subsequent stages

1. Validate the unchanged Human style in the widget lab, Quick lab, GUI-only probes and real applications. Include Dolphin Properties (a recent regression was reverted in the baseline). Capture reproducible widget states before changing visual code.
2. Migrate remaining Human-specific painting, geometry and palette decisions out of shared style/helper paths incrementally. Preserve delegate lifetime safety, painter state and null-widget handling. Keep generic animations, event handling, layout plumbing, and compatibility fixes common. Extract common drawing utilities only where their semantics actually match.
3. Pin and verify the Ubuntu 10.10 release theme and GTK2 Murrine engine source, including patches and licenses. Record original widget states and metrics in a reference VM. Implement the Ambiance renderer from the historical source, not from later Unity-era themes.
4. Add an independent Ambiance style factory key and metadata only when the native renderer, metrics and palette are usable. Integrate Qt Quick separately where existing Human-only QML needs theme-specific implementation. Keep independent settings and avoid application-wide mutable theme state.
5. Require regression checks for Human and source-reference comparisons for Ambiance across enabled, disabled, focus, hover, pressed, checked, orientation and scaling states.

## Ambiance colour policy

Ambiance Light and Ambiance Dark are native KDE colour schemes. The renderer uses the live QPalette for neutral roles and QPalette::Accent (Highlight on older Qt) for historically orange surfaces, not a fixed application palette. Header and Complementary roles provide the contrasting chrome for the bundled schemes; locally supplied unrelated palettes use derived chrome. Both colour schemes work with the same AmbianceQt style. Arbitrary palettes remain supported; historical accuracy is specific to the bundled light scheme. The dark scheme and additional semantic roles are modern adaptations. Human remains unchanged. Qt Quick must consume the same colour roles.

## Historical source acquisition

Target the release-era source packages listed by Ubuntu's old-releases archive on 2010-10-05: light-themes 0.1.8.2 and gtk2-engines-murrine 0.98.1.1-0ubuntu1 (upstream tarball plus Ubuntu diff). Archive directories:

- https://old-releases.ubuntu.com/ubuntu/pool/main/l/light-themes/
- https://old-releases.ubuntu.com/ubuntu/pool/main/g/gtk2-engines-murrine/

Verify the downloaded archives against their .dsc checksums, inspect the GTK2 rc files, applied engine patches and copyright notices before deriving paint parameters. No later Ambiance revisions should be silently substituted. The supplied archives have been verified against the descriptor SHA-256 values. See [reference audit](ambiance-reference.md) for exact hashes, licensing, parameters, and remaining visual verification.

## Upstream maintenance

Retain existing upstream file paths and minimize changes in Breeze-derived event, geometry and dispatch code. Keep theme-specific code outside upstream files where feasible. Maintain one upstream integration path and test both styles when merging an upstream update. Do not duplicate the entire style or Qt Quick codebase merely to add another appearance.

## Validation

Build in an isolated build directory; do not install untested changes system-wide. Test with the repository's existing widget-lab and quick-lab tools. The first migration is not accepted as visually unchanged until runtime regression checks pass.

## Local regression command

After the initial baseline and probe builds are configured, run `bash widget-lab/check-regression.sh` from the development worktree. This builds the current plugin and probe, compares both against the existing baseline, and prints one pass line or the failure details. Build warnings remain in `build/regression-build.log`.

## Ambiance Qt Quick strategy

Prefer the upstream org.kde.desktop Qt Quick Controls style and its Kirigami/QStyle bridge rather than copying HumanQtQuick. Introduce Ambiance-specific QML only for demonstrated gaps that cannot be addressed at the shared QStyle boundary. Validate both QApplication and QGuiApplication and preserve native KDE colour scheme and accent handling.
