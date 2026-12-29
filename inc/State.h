#pragma once

#include "Context.h"
#include "Eventable.h"
#include "Updatable.h"

namespace bb
{
   class StateStack;

   enum class StateID : int
   {
      NONE = 0,
      MENU,
      GAME,
      GUIDE,
      END
   };

   class State : public sf::Drawable, public Eventable, public Updatable
   {
   public:
      State(StateStack* stack);

   protected:
      void popState();
      void pushState(StateID id, int param = 0);

   private:
      StateStack* m_stack;
   };
}
