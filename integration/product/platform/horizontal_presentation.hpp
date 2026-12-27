#pragma once
#include "horizontal_viewport_adapter.hpp"
#include "visual_cursor_navigator.hpp"
#include "font_port.hpp"
#include "reader_display.hpp"
#include "editor_geometry.hpp"

namespace s3app {
// The only active presentation in Phase 2A. It can read, but cannot write, the
// shared body. All logical movements are submitted to BodyEditor.
class HorizontalPresentation final {
 public:
  HorizontalPresentation(const editor::Document& document,
                         const s3host::FontPort& font) noexcept
      : layout({284,editor_geometry::horizontalBodyHeight,font.lineHeight(),font.defaultAdvance(),
                font.defaultAdvance(),0,&s3host::FontPort::advance,&font,
                // Modified 2026-12-25: only this 28 px body owns C spacing.
                font.defaultAdvance()==28 && font.lineHeight()==34}),
        navigator(document,layout),position(document,navigator) {}
  void setFindOpen(bool open) noexcept {
    const auto height=open?editor_geometry::findBodyHeight:editor_geometry::horizontalBodyHeight;
    if(layout.heightPx()!=height){layout.setHeightPx(height);navigator.rebindViewportGeometry(!open);}
  }
  hanime::renderer::LayoutEngine layout;
  editor::visual_nav::VisualCursorNavigator navigator;
  editor::presentation::HorizontalViewportAdapter position;
};
} // namespace s3app
