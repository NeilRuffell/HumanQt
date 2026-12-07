# Maverick Ambiance reference audit

The supplied source archives were extracted and checked against the SHA-256 entries in their signed .dsc descriptors. The PGP signatures themselves were not authenticated.

| Archive | SHA-256 |
| --- | --- |
| light-themes_0.1.8.2.tar.gz | f6bee59f6e1aff152de669a6cd3a3aacef23e8a8bee9dddd1a218d4896d0dfa4 |
| gtk2-engines-murrine_0.98.1.1.orig.tar.gz | 8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353 |
| gtk2-engines-murrine_0.98.1.1-0ubuntu1.diff.gz | 33a0fc6ad3f83a3608bcbde2aa4c09d1b23045aeaf997c313917ff2912ca1823 |

The Ubuntu patch series contains only the commented-out 01_display_only_selected_menu_items.patch. No listed engine patch is enabled.

## Attribution and licensing

Light Themes: Kenneth Wimer / Ubuntu Artwork Team; Copyright (c) Canonical Ltd 2004–2010. The package's debian/copyright licenses artwork under CC BY-SA 3.0 or later, with trademark and look-and-feel reservation. See https://creativecommons.org/licenses/by-sa/3.0/ and the original package notice. No original artwork or trademark assets are bundled by this patch; numeric configuration parameters are used as references.

Murrine: Copyright (C) 2006–2009 Andrea Cimitan. The cited engine source headers license the library under GNU Library GPL version 2 or later. The adapted Qt code is distributed under GPL-3.0-or-later, consistent with the library license's conversion provision; retain the original attribution. Sources: https://old-releases.ubuntu.com/ubuntu/pool/main/g/gtk2-engines-murrine/ and https://old-releases.ubuntu.com/ubuntu/pool/main/l/light-themes/.

## Source mappings

- Ambiance/gtk-2.0/gtkrc: default, dark, button, notebook_button, entry, menu, menu_item, menubar, menubar_item, scrollbar, scale, radiocheck, progressbar.
- src/cairo-support.c: murrine_shade, murrine_mix_color, murrine_get_contrast, murrine_get_decreased_shade, murrine_set_gradient, murrine_draw_lightborder, murrine_draw_glaze, murrine_draw_blur_glow.
- src/murrine_draw.c: murrine_draw_button, murrine_draw_entry, murrine_draw_menubar, murrine_draw_menuitem, murrine_draw_menu_frame.
- src/murrine_style.c: murrine_style_realize, neutral shade and accent spot factors.

## First implementation

ambiancesurfaces.cpp implements fixed role palettes, source-derived initial metrics, HSL shade/contrast/mix, command and notebook buttons, entry frames, dark menu bar, popup and selected menu surfaces. Dark application surfaces are an explicit new adaptation using the historical dark family. All coordinates are logical pixels; no X11 or GTK dependency. No new style is registered yet. The standalone lab links the same source as the plugin, not a second theme implementation.

Known limitations: Murrine blur glow and menu glow are provisional vector approximations. Cairo/Qt rasterization, widget geometry mapping (including Qt tab overlap sign), inactive/disabled foreground contrast, default button and focus details, and actual reference screenshots need validation. Some shared metric defaults remain until the relevant GTK2 controls are audited. No claim of GTK2 pixel parity is made. The lab's smoke tests verify painting and clipping across profiles and DPRs, not visual equivalence.

## Range controls, indicators and notebook surfaces

Second surface milestone uses gtkrc radiocheck, scale, scrollbar, progressbar and notebook settings and the corresponding functions in murrine_draw.c. Source constants include the 6px scale trough, 14px scale handle length, 23px handle cross-axis width, 13px scrollbar width, 31px minimum scrollbar thumb length, contrast-adjusted shade and spot factors, 18-unit checkmark polygon, and progressbarstyle 0 (no stripes). Qt paths and orientation transforms are shared across light and dark profiles. The scrollbar stepper treatment, exact shadow/glow, notebook join geometry, indicator context selection and GTK2 pixel comparisons remain incomplete. The disabled menu text is intentionally retained from gtkrc; the separate combo-popup workaround specifies #99958b. These are still standalone surface tests, not fully interactive widgets or a registered style.

## Experimental interactive integration

AmbianceRenderer implements the same renderer interface independently of HumanRenderer. Direct plugin creation accepts AmbianceQt and AmbianceQtDark for laboratory use; neither key is published in the plugin metadata. The widget lab supports --style-library PATH KEY and explicitly applies the style palette. AMBIANCE_PREVIEW_ACCENT is a process-local experimental override, not the final settings interface. The shared Style retains geometry, input, labels, and animation dispatch. Menu palette roles and slider handle geometry have dedicated seams. Remaining limitations include combo popup text, context-specific toolbar/button colours, busy progress, progress fill seam, focus and notebook joins, auxiliary painters (provisional), shared Human-specific inline behavior, and Qt Quick. No claim of historical pixel equivalence or full Wayland validation.

The lab consumes its own options before QApplication construction, including the previous --plugin alias, to avoid Qt's reserved generic plugin argument. Explicit style requests fail rather than silently using the desktop style. --verify-style checks the active style pointer, fixed Ambiance window colour and slider length without opening a window. Interactive mode checks the style again after showing the window and reports the actual device pixel ratio.

## Interactive visual corrections

At the user's 150% display scale, the first live widget screenshots exposed double-framed child editors, two separately rounded spin stepper surfaces and low dark-mode handle contrast. The frameless entry path now respects lineWidth=0; the spin panel is rendered once with a clipped pressed half, based on Murrine's default spinbuttonstyle=0. Editable combo spacing is per-theme; the 24px arrow panel and no gap are a provisional Qt mapping, not a verified historical size. Dark-only neutral control outlines and range handles use an explicit fixed #77746c role; this is a new accessibility-oriented adaptation, not original GTK2 data. The lab forces a local menu bar for inspection without changing application-wide menu behavior. Human defaults are unchanged. Further GTK2 comparisons are required.

## Native reference fixture and integration corrections

The reference lab uses original GTK2 controls, the verified Maverick gtkrc and a private build of Murrine 0.98.1.1 with the Ubuntu package's --enable-animation configure option. No system theme or engine is installed. It verifies the engine type and private module mapping on Linux. Current GTK2/Cairo/font versions and XWayland scaling may differ from 2010; compare logical geometry and states, not assume pixel equivalence. The build requires GTK2/pixman development headers and intltool; the historical build has not yet been tested on the user's host. The determinate progress path now paints trough and contents together; busy animation is unchanged. Button and scale focus use the source's focusstyle 3 alpha values with provisional Qt geometry. Human rendering retains the default dispatch. The regression script also validates both Ambiance factory keys and all surface smoke tests.

### Modern C compiler compatibility

The original 0.98.1.1 archive defines four functions without declaring them in the appropriate headers: murrine_object_is_a, murrine_widget_is_ltr, murrine_rc_style_register_types, and murrine_style_register_types. The private reference build adds declarations matching the original definitions after archive checksum verification. It does not suppress compiler errors or change rendering code. The source archives remain untouched. The build script reports errors from the entire log as well as its final lines. Compilation on the target machine remains to be verified.

## First live GTK2 comparison

The supplied native GTK2 screenshot confirms joined editable combos, a single small down arrow on both combo types, etched grips on scale/scrollbar handles, small scrollbar stepper arrows in separate rounded panels, and an orange mixed checkbox without a dash. This patch maps these visible details to Qt, with renderer hooks retaining shared subcontrol layout and hit testing. The original 14x23 logical slider dimensions remain until DPR-normalized comparison; the apparent screenshot-size difference alone is not enough to change them. The Qt grip stroke positions, stepper geometry and combo clipping are provisional visual mappings, not a pixel-exact port. The screenshot uses a different effective window size from the Qt lab; no pixel-by-pixel equivalence is asserted. Human renderer defaults are unchanged.

## Live widget validation and chrome detail

The updated light Qt screenshot confirms joined editable combos, single arrows, grip marks and the plain orange mixed indicator. It still shows large password circles and thin menu-item seams. Ambiance now selects U+2022 as a closer match to the observed GTK2 password mark and disables antialiasing for opaque menu chrome; the Human platform hint is unchanged. The full widget lab verification renders every tab in both layout directions, with light, dark and a custom accent. This tests live widget construction, palette and style identity, and rendering completion; it is not a historical pixel comparison, interaction coverage, or a Wayland test. Additional visual checks are needed to confirm seam elimination.

## Private Qt factory discovery and application smoke tests

At 5a583d7 the user passed 10,540 Human regression cases, 2,280 surface tests and 78 live page renders. Native Wayland activation at 2290f33 reported a widget DPR of 2 despite the configured 150% display setting. The lab now reports settled window, widget and screen DPR separately, plus relevant overrides. No scale is forced. The experimental keys are advertised in the development plugin metadata; they will be visible if someone installs this branch, so do not install it yet. `stage-ambiance.sh` creates a private plugin directory under build; use process-local QT_PLUGIN_PATH and QT_STYLE_OVERRIDE. The factory probe checks ordinary QApplication startup without direct loader injection or manual palette assignment. Dolphin --new-window bypasses existing-instance attachment in current upstream source. Application-specific KDE palette handling, settings writes by ordinary applications, Qt Quick and historical visual equivalence remain outside this verification. No global settings or installation are performed by the staging script.

## Palette architecture revision

Dolphin's dark screenshot revealed a conflict between the forced Qt palette and KColorScheme's view background. Superseding the earlier fixed-palette policy, the live renderer now consumes the caller's palette on every paint; no renderer palette override or cached accent remains. Header and Complementary supply KDE chrome when the base palette agrees with the KDE scheme, with a palette-derived fallback for explicitly local palettes. The two native .colors files contain reference colours plus newly selected semantic/disabled roles; exact GTK2 state-effect equivalence is not claimed. AmbianceQtDark is temporarily retained as a compatibility alias for the same style, not a separate dark renderer. The test-only palette loader verifies the supplied schemes independently of platform settings; custom-accent tests use explicit Qt palette roles. The private application launcher exercises the real KDE configuration path without installing anything or modifying the user's existing configuration. Native accent changes and actual Dolphin colour roles require further host validation. Qt Quick is not integrated yet.

## Native accent smoke test

The user-provided Dolphin screenshots at 783afdc show coherent light and dark backgrounds in icon view and correctly contrasting header text. Details view and native accent application still need validation. The preview launcher optionally invokes Plasma's own plasma-apply-colorscheme --accent-color command in a private D-Bus session with isolated configuration/data directories. Neither TintFactor nor titlebar accent colouring is enabled in the supplied schemes. The factory probe checks unchanged Window, Base and Button roles, native KDE View and Selection agreement with QPalette, and the requested focus colour. Plasma may adjust effective selection for contrast; do not require the selection RGB to be identical to the requested accent. This is a startup test, not live desktop palette-change notification validation. No renderer changes in this patch.

## Native Qt Quick bridge validation

The blue-accent Dolphin screenshots show the expected blue default button, capacity indicator and selection with unchanged neutral surfaces. Native accent CLI return status has not been supplied. KDE qqc2-desktop-style's KQuickStyleItem uses QApplication::style() in widget applications and a QStyleFactory instance based on kdeglobals [KDE] widgetStyle in pure QGuiApplication processes. Its palette is obtained through the Kirigami platform theme. Use this upstream path before introducing any Ambiance-specific QML. The new probe runs both process types against the two private colour schemes and checks the Ambiance tab overlap and scrollbar extent through the actual QML StyleItem, then grabs a rendered window. A QML fixture provides controls and Kirigami colour-role examples for visual inspection. No claim of complete Qt Quick parity is made until visual and interaction testing. HumanQt's custom QML remains untouched.

## Qt Quick validation and application style registration

At aeb7c45 the host passed both application types in both schemes on Wayland at effective DPR 1.5. The screenshot confirmed use of the existing QStyle bridge. Upstream CheckIndicator.qml requests Kirigami.Theme.Button, and plasmadesktoptheme.cpp maps all Base/Window/Button roles to the chosen colour set. For recognized KQuickStyleItem indicators whose palette matches that native Button set, recover native View and Window roles instead of forcing white or using the button colour for the unchecked interior. Ordinary widget palettes and nonmatching local palettes are unaffected. Qt Quick password masking is supplied by the Qt Quick TextInput/Qt style hints, not the QStyle line-edit hint; RangeSlider and Switch use independent QML graphics. These are known gaps, not fixed by this patch. The highlighted Quick button also differs from a real QStyle default button; avoid treating focus as default globally. Add native .themerc registration, hide the legacy alias in the KDE model, stage both schemes for isolated KCM discovery. The new live accent test uses a private D-Bus session and isolated KDE configuration, checks agreement between QGuiApplication and Kirigami, unchanged neutral roles, and a rendered window. It does not establish pixel-equivalent recolouring or desktop-wide live updates; host results remain pending. No system-wide installation is performed.

## Live accent harness correction

At a908492 the host passed 10,540 Human comparisons, 2,280 surface cases, 78 widget page renders, all three factory probes, all four Wayland Quick cases at DPR 1.5, and visual KCM registration. The live probe printed successful native accent application but exited without a live-update result; unrelated portal/service messages were present. The poll callback had a dangling reference to the outer single-shot closure's captured window pointer. The corrected callback captures the pointer and application pointer by value and explicitly references main-scope timer/process objects. This is a definite harness bug, not a proven explanation for the observed exit. The private live test uses a minimal D-Bus configuration without service activation, the KDE platform theme, offscreen rendering, and the software Quick backend. Each case reports an exit status and runs independently, with a watchdog. Native Wayland rendering remains separately tested. No production renderer changes or desktop settings modifications in this patch. Host verification pending.

## Live accent notification diagnostics

At b48789a all four private offscreen probes completed normally and reported that the native CLI succeeded but neither Qt nor Kirigami changed palette (exit 12). Upstream plasma-workspace kcms-common.cpp sends /KGlobalSettings org.kde.KGlobalSettings.notifyChange(0,0) for PaletteChanged, and plasma-integration qt6/src/platformtheme/khintssettings.cpp reloads the platform palette in slotNotifyChange unless an application scheme path is explicitly set. The harness now separately logs the committed palette, observed D-Bus notifications, the application scheme-path property and both live palettes. It explicitly permits private broadcast signals, and if the CLI alone does not refresh the application it repeats the same native signal after verifying disk persistence. A post-write replay success is distinguished from spontaneous CLI success. The Fusion control uses the same native configuration path with the standard Qt style, not Ambiance. No production palette changes, no forced palette update, and no desktop settings changes. Actual cause remains unconfirmed until host results arrive.
