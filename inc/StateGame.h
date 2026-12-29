#pragma once

#include "Block.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Player.h"
#include "State.h"
#include "Upgrade.h"

namespace bb
{
   class StateGame : public State
   {
   public:
      StateGame(StateStack* stack, int players);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

      friend class Player;

   private:
      void checkEnd();

      void updateDestructions(float dt);
      void addDestruction(float x, float y);

      void initializeBlocks();
      void addBlock(BlockType type, float x, float y);

      void updateBombs(float dt);
      void addBomb(BombType type, float x, float y, int player_id);

      void updateExplosions(float dt);
      void addExplosion(BombType type, float x, float y);

      void initializePlayers(int players);
      void updatePlayers(float dt);

      void updateUpgrades(float dt);
      void addUpgrade(UpgradeType type, float x, float y);

      void updateSounds();
      void playSound(SoundID id);

      std::vector<AnimatedSprite> m_destructions;
      std::vector<std::shared_ptr<Block>> m_blocks;
      std::vector<std::shared_ptr<Bomb>> m_bombs;
      std::vector<std::shared_ptr<Explosion>> m_explosions;
      std::vector<std::shared_ptr<Player>> m_players;
      std::vector<std::shared_ptr<Upgrade>> m_upgrades;
      std::vector<std::shared_ptr<sf::Sound>> m_sounds;
   };
}
