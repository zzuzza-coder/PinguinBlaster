#pragma once

#include "Eventable.h"
#include "State.h"
#include "Updatable.h"

#include <stack>

namespace bb
{
   class StateStack final : public sf::Drawable, public Eventable, public Updatable
   {
   public:
      StateStack();
      StateStack(StateID start_state_id);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

      void popState();
      void pushState(StateID id, int param = 0);

   private:
      void applyPendingActions();

      struct PendingAction
      {
         enum class Action : int
         {
            POP = 0,
            PUSH
         } action;
         StateID stateId = StateID::NONE;
         int param = 0;
      };

      std::vector<PendingAction> m_pending_actions;
      std::vector<std::shared_ptr<State>> m_stack;
   };
}
