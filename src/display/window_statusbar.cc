#include "config.h"

#include "display/color_map.h"
#include <torrent/rate.h>
#include <torrent/torrent.h>

#include "control.h"
#include "canvas.h"
#include "utils.h"
#include "window_statusbar.h"

namespace display {

void
WindowStatusbar::redraw() {
  schedule_update();

  std::vector<char> buffer(m_canvas->width() + 1);
  char* last = buffer.data() + m_canvas->width();

  char* position = print_status_info(buffer.data(), last);
  std::string info(buffer.data());
  std::string extra;

  last = last - (position - buffer.data());

  if (last > buffer.data()) {
    print_status_extra(buffer.data(), last);
    extra = buffer.data();
  }

  m_canvas->print_line(0, info, extra, 0, RCOLOR_FOOTER);

  m_lastTick = control->tick();
}

}
