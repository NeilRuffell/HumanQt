// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick.Controls as C

// Preserve native TextField behaviour, including echo mode and editing.
C.TextField {
    passwordCharacter: "\u2022"
}
