#pragma once

#include "MenuItem.h"
#include "State.h"

namespace bb
{
   class StateMenu final : public State
   {
   public:
      StateMenu(StateStack* stack);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void updateSelected(int direction);
      void performSelected();

      sf::Text m_title;
      int m_selected = 0;
      std::vector<MenuItem> m_items;
   };
}
