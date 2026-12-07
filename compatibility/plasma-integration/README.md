# Plasma integration compatibility proposal

This patch is a local candidate for KDE plasma-integration, not a patch to the HumanQt plugin itself. Source: [KDE/plasma-integration master](https://github.com/KDE/plasma-integration/blob/master/qt6/src/platformtheme/kdeplatformtheme.cpp), inspected blob `b630d226a8b4d67b666e159c13dda2d84ba3a419`. It applies at the native Quick style selection boundary for pure QGuiApplication only. It is not an upstream submission or a supported distribution package.

Do not replace the system platform plugin with an untested build. First run the native startup diagnostic, identify the installed distribution version, obtain its matching source, and validate the patch against that source. A separate isolated build and runtime test must verify both default palettes, explicit style overrides, missing module fallback and other widget styles. The existing QApplication path is unaffected. No global Quick environment variable is required by this proposal.
