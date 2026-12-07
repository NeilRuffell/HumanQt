// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "breezemetrics.h"

namespace Breeze
{
// Logical-pixel geometry. A style owns an immutable profile; painting,
// size hints, subcontrol rectangles and hit testing consume the same values.
// Defaults preserve HumanQt's existing metrics. New renderers may provide
// source-derived overrides without changing the shared layout implementation.
struct ThemeMetrics {
    int Button_ItemSpacing = Metrics::Button_ItemSpacing;
    int Button_MarginWidth = Metrics::Button_MarginWidth;
    int Button_MinWidth = Metrics::Button_MinWidth;
    int CheckBox_FocusMarginWidth = Metrics::CheckBox_FocusMarginWidth;
    int CheckBox_ItemSpacing = Metrics::CheckBox_ItemSpacing;
    int CheckBox_Radius = Metrics::CheckBox_Radius;
    int CheckBox_Size = Metrics::CheckBox_Size;
    int ComboBox_FrameWidth = Metrics::ComboBox_FrameWidth;
    int ComboBox_ItemMarginWidth = Metrics::ComboBox_ItemMarginWidth;
    int Layout_ChildMarginWidth = Metrics::Layout_ChildMarginWidth;
    int Layout_DefaultSpacing = Metrics::Layout_DefaultSpacing;
    int Layout_TopLevelMarginWidth = Metrics::Layout_TopLevelMarginWidth;
    int LineEdit_FrameWidth = Metrics::LineEdit_FrameWidth;
    int MenuBarItem_MarginHeight = Metrics::MenuBarItem_MarginHeight;
    int MenuBarItem_MarginWidth = Metrics::MenuBarItem_MarginWidth;
    int MenuButton_IndicatorWidth = Metrics::MenuButton_IndicatorWidth;
    int MenuItem_AcceleratorSpace = Metrics::MenuItem_AcceleratorSpace;
    int MenuItem_ExtraLeftMargin = Metrics::MenuItem_ExtraLeftMargin;
    int MenuItem_HighlightGap = Metrics::MenuItem_HighlightGap;
    int MenuItem_ItemSpacing = Metrics::MenuItem_ItemSpacing;
    int MenuItem_MarginHeight = Metrics::MenuItem_MarginHeight;
    int MenuItem_MarginWidth = Metrics::MenuItem_MarginWidth;
    int MenuItem_TextLeftMargin = Metrics::MenuItem_TextLeftMargin;
    int SpinBox_ArrowButtonWidth = Metrics::SpinBox_ArrowButtonWidth;
    int SpinBox_FrameWidth = Metrics::SpinBox_FrameWidth;
    int ToolButton_InlineIndicatorWidth = Metrics::ToolButton_InlineIndicatorWidth;
    int ToolButton_ItemSpacing = Metrics::ToolButton_ItemSpacing;
    int ToolButton_MarginWidth = Metrics::ToolButton_MarginWidth;
};
}
