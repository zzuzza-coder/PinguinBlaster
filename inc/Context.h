#pragma once

#include "Resources.h"

#include <SFML/Graphics.hpp>

namespace bb
{
   class Context
   {
   public:
      Context(Context&) = delete;
      void operator=(const Context&) = delete;

      static Context* get();

      sf::RenderWindow window;
      Resources resources;
      sf::Time time_per_frame;

   protected:
      Context(const sf::VideoMode video_mode,
         const std::string& window_name, const sf::Time& time_per_frame);
   };
}
