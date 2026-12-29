#include "../inc/Context.h"

namespace bb
{
   Context::Context(const sf::VideoMode video_mode,
      const std::string& window_name, const sf::Time& time_per_frame)
      : window(video_mode, window_name), time_per_frame(time_per_frame)
   {
      window.setFramerateLimit(0);
      window.setVerticalSyncEnabled(true);
   }

   Context* Context::get()
   {
      static Context context(sf::VideoMode(480, 480), "Penguin Blaster", sf::milliseconds(16));
      return &context;
   }
}
