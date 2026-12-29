#pragma once

#include "State.h"

namespace bb
{
   class StateGuide final : public State
   {
   public:
      StateGuide(StateStack* stack);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void backToMenu();

      sf::Text m_text;
   };
}
