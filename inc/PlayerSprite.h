#pragma once

#include <SFML/Graphics.hpp>

#include "Updatable.h"

namespace bb
{
   enum class PlayerAnimation : int
   {
      IDLE_DOWN = 0,
      IDLE_RIGHT,
      IDLE_UP,
      IDLE_LEFT,
      RUN_DOWN,
      RUN_RIGHT,
      RUN_UP,
      RUN_LEFT,
      DEAD
   };

   class PlayerSprite final : public sf::Drawable, public Updatable
   {
   public:
      PlayerSprite(int id, const sf::Vector2f& position);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void update(float dt) override;

      bool isDying() const;
      bool isDead() const;

      PlayerAnimation getAnimation() const;
      void setAnimation(PlayerAnimation animation);

      sf::Vector2f getPosition() const;
      void setPosition(const sf::Vector2f& position);

      float getRunTimePerFrame() const;
      void setRunTimePerFrame(float run_time_per_frame);

   private:
      sf::Sprite m_sprite;
      float m_time = 0.f;
      float m_idle_time_per_frame = 0.3f;
      float m_run_time_per_frame = 0.2f;
      int m_frames = 4;
      bool m_dead = false;
   };
}
