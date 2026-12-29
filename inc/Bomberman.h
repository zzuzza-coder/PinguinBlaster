#pragma once

#include "StateStack.h"

namespace bb
{
   class Bomberman
   {
   public:
      Bomberman();

      void run();
      void draw();
      void events();
      void update();

   private:
      StateStack m_state_stack;
   };
}
