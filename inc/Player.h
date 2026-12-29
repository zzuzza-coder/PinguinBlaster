#pragma once

#include <SFML/Graphics.hpp>

#include "Block.h"
#include "Bomb.h"
#include "Eventable.h"
#include "PlayerSprite.h"

namespace bb
{
   class StateGame;

   class Player final : public Collisionable, public sf::Drawable,
      public Eventable, public Updatable
   {
   public:
      Player(int id, const sf::Vector2f& position, StateGame& game);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;
      sf::FloatRect getCollisionRect() const override;

      sf::FloatRect getCollisionRectBlocks() const;

      int getBombs() const;
      void setBombs(int bombs);

      sf::Vector2f getPosition() const;
      void setPosition(const sf::Vector2f& position);

      bool isDead() const;
      bool isDying() const;
      void setDying(bool dead);

      void randomSound();

   private:
      PlayerSprite m_sprite;
      sf::FloatRect m_collision_rect;
      sf::FloatRect m_collision_rect_blocks;
      sf::Vector2f m_direction = sf::Vector2f();
      float m_speed = 1.f;
      int m_id = 0;
      int m_bombs = 1;
      BombType m_bomb_type = BombType::Normal;
      sf::Keyboard::Key m_keys[5] = {};

      StateGame& m_game;
   };
}
