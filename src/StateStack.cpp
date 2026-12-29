#include "../inc/StateEnd.h"
#include "../inc/StateGame.h"
#include "../inc/StateGuide.h"
#include "../inc/StateMenu.h"
#include "../inc/StateStack.h"

namespace bb
{
   StateStack::StateStack()
   {
   }

   StateStack::StateStack(StateID start_state_id)
   {
      pushState(start_state_id);
   }

   void StateStack::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      if (!m_stack.empty())
      {
         target.draw(*m_stack.back(), states);
      }
   }

   void StateStack::event(const sf::Event& event)
   {
      if (!m_stack.empty())
      {
         m_stack.back()->event(event);
      }

      applyPendingActions();
   }

   void StateStack::update(float dt)
   {
      if (!m_stack.empty())
      {
         m_stack.back()->update(dt);
      }

      applyPendingActions();
   }

   void StateStack::popState()
   {
      m_pending_actions.push_back({ PendingAction::Action::POP });
   }

   void StateStack::pushState(StateID id, int param)
   {
      m_pending_actions.push_back({ PendingAction::Action::PUSH, id, param });
   }

   void StateStack::applyPendingActions()
   {
      for (const auto& pending_action : m_pending_actions)
      {
         switch (pending_action.action)
         {
         case PendingAction::Action::POP:
            m_stack.pop_back();
            break;
         case PendingAction::Action::PUSH:
            switch (pending_action.stateId)
            {
            case StateID::MENU:
               m_stack.push_back(std::make_unique<StateMenu>(this));
               break;
            case StateID::GAME:
               m_stack.push_back(std::make_unique<StateGame>(this, pending_action.param));
               break;
            case StateID::GUIDE:
               m_stack.push_back(std::make_unique<StateGuide>(this));
               break;
            case StateID::END:
               m_stack.push_back(std::make_unique<StateEnd>(this, pending_action.param));
               break;
            case StateID::NONE:
            default:
               throw std::runtime_error("StateStack::applyPendingActions Wrong stack id");
               break;
            }
            break;
         default:
            throw std::runtime_error("StateStack::applyPendingActions Wrong pending action");
            break;
         }
      }

      m_pending_actions.clear();
   }
}
