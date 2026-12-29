#pragma once

#include "State.h"

namespace bb
{
   class StateEnd final : public State
   {
   public:
      StateEnd(StateStack* stack, int win_player_id);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void backToMenu();

      sf::Text m_text;
   };
}
