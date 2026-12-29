#include "../inc/State.h"
#include "../inc/StateStack.h"

namespace bb
{
   State::State(StateStack* stack) : m_stack(stack)
   {
      if (m_stack == nullptr)
      {
         throw std::runtime_error("State::State Stack is nullptr");
      }
   }

   void State::popState()
   {
      m_stack->popState();
   }

   void State::pushState(StateID id, int param)
   {
      m_stack->pushState(id, param);
   }
}
