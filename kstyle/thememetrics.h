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
    int ComboBox_EditableButtonWidth = 26;
    int ComboBox_EditableGap = 2;
    int ComboBox_EditableFieldInset = 2;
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
    int Frame_FrameRadius = Metrics::Frame_FrameRadius;
    int Frame_FrameWidth = Metrics::Frame_FrameWidth;
    int GroupBox_TitleMarginWidth = Metrics::GroupBox_TitleMarginWidth;
    int Header_ArrowSize = Metrics::Header_ArrowSize;
    int Header_ItemSpacing = Metrics::Header_ItemSpacing;
    int Header_MarginWidth = Metrics::Header_MarginWidth;
    int ItemView_FirstItemTopMarginHeight = Metrics::ItemView_FirstItemTopMarginHeight;
    int ItemView_ItemMarginBottom = Metrics::ItemView_ItemMarginBottom;
    int ItemView_ItemMarginLeft = Metrics::ItemView_ItemMarginLeft;
    int ItemView_ItemMarginRight = Metrics::ItemView_ItemMarginRight;
    int ItemView_ItemMarginTop = Metrics::ItemView_ItemMarginTop;
    int ItemView_ItemPaddingHeight = Metrics::ItemView_ItemPaddingHeight;
    int ItemView_ItemPaddingWidth = Metrics::ItemView_ItemPaddingWidth;
    int Menu_FrameWidth = Metrics::Menu_FrameWidth;
    int ProgressBar_BusyIndicatorSize = Metrics::ProgressBar_BusyIndicatorSize;
    int ProgressBar_ItemSpacing = Metrics::ProgressBar_ItemSpacing;
    int ProgressBar_Thickness = Metrics::ProgressBar_Thickness;
    int ScrollBar_DoubleButtonHeight = Metrics::ScrollBar_DoubleButtonHeight;
    int ScrollBar_Extend = Metrics::ScrollBar_Extend;
    int ScrollBar_MinSliderHeight = Metrics::ScrollBar_MinSliderHeight;
    int ScrollBar_NoButtonHeight = Metrics::ScrollBar_NoButtonHeight;
    int ScrollBar_SingleButtonHeight = Metrics::ScrollBar_SingleButtonHeight;
    int ScrollBar_SliderWidth = Metrics::ScrollBar_SliderWidth;
    int Slider_ControlThickness = Metrics::Slider_ControlThickness;
    int Slider_HandleLength = 20;
    int Slider_HandleThickness = 13;
    int Slider_GrooveThickness = Metrics::Slider_GrooveThickness;
    int Slider_TickLength = Metrics::Slider_TickLength;
    int Slider_TickMarginWidth = Metrics::Slider_TickMarginWidth;
    int SmallArrowSize = Metrics::SmallArrowSize;
    int Splitter_SplitterWidth = Metrics::Splitter_SplitterWidth;
    int TabBar_ActiveEffectSize = Metrics::TabBar_ActiveEffectSize;
    int TabBar_BaseOverlap = Metrics::TabBar_BaseOverlap;
    int TabBar_StaticTabMinHeight = Metrics::TabBar_StaticTabMinHeight;
    int TabBar_TabItemSpacing = Metrics::TabBar_TabItemSpacing;
    int TabBar_TabMarginHeight = Metrics::TabBar_TabMarginHeight;
    int TabBar_TabMarginWidth = Metrics::TabBar_TabMarginWidth;
    int TabBar_TabMinHeight = Metrics::TabBar_TabMinHeight;
    int TabBar_TabMinWidth = Metrics::TabBar_TabMinWidth;
    int TabBar_TabOverlap = Metrics::TabBar_TabOverlap;
    int TabWidget_DialogHorizontalMargin = Metrics::TabWidget_DialogHorizontalMargin;
    int TabWidget_DialogPageMargin = Metrics::TabWidget_DialogPageMargin;
    int TabWidget_DialogVerticalMargin = Metrics::TabWidget_DialogVerticalMargin;
    int TabWidget_MarginWidth = Metrics::TabWidget_MarginWidth;
    int TitleBar_MarginWidth = Metrics::TitleBar_MarginWidth;
    int ToolBar_FrameWidth = Metrics::ToolBar_FrameWidth;
    int ToolBar_HandleExtent = Metrics::ToolBar_HandleExtent;
    int ToolBar_HandleWidth = Metrics::ToolBar_HandleWidth;
    int ToolBar_ItemMargin = Metrics::ToolBar_ItemMargin;
    int ToolBar_ItemSpacing = Metrics::ToolBar_ItemSpacing;
    int ToolBar_SeparatorVerticalMargin = Metrics::ToolBar_SeparatorVerticalMargin;
    int ToolBar_SeparatorWidth = Metrics::ToolBar_SeparatorWidth;
    int ToolBox_TabItemSpacing = Metrics::ToolBox_TabItemSpacing;
    int ToolBox_TabMarginWidth = Metrics::ToolBox_TabMarginWidth;
    int ToolBox_TabMinWidth = Metrics::ToolBox_TabMinWidth;
    int ToolTip_FrameWidth = Metrics::ToolTip_FrameWidth;
};
}
