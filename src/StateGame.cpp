#include "../inc/StateGame.h"

#include <random>

namespace bb
{
   StateGame::StateGame(StateStack* stack, int players) : State(stack)
   {
      initializeBlocks();
      initializePlayers(players);
   }

   void StateGame::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      for (const auto& block : m_blocks)
      {
         target.draw(*block);
      }

      for (const auto& explosion : m_explosions)
      {
         if (explosion->hasEnded())
         {
            target.draw(*explosion);
         }
      }

      for (const auto& upgrade : m_upgrades)
      {
         target.draw(*upgrade);
      }

      for (const auto& player : m_players)
      {
         target.draw(*player);
      }

      for (const auto& bomb : m_bombs)
      {
         target.draw(*bomb);
      }

      for (const auto& destruction : m_destructions)
      {
         target.draw(destruction);
      }

      for (const auto& explosion : m_explosions)
      {
         if (!explosion->hasEnded())
         {
            target.draw(*explosion);
         }
      }
   }

   void StateGame::event(const sf::Event& event)
   {
      if (event.type == sf::Event::KeyReleased)
      {
         switch (event.key.code)
         {
         case sf::Keyboard::Escape:
            popState();
            break;
         }
      }

      if (event.type == sf::Event::MouseButtonReleased)
      {
         const auto position = Context::get()->window.mapPixelToCoords(
            {event.mouseButton.x, event.mouseButton.y}) - sf::Vector2f(16.f, 16.f);
         switch (event.mouseButton.button)
         {
         case sf::Mouse::Left:
            addBomb(BombType::Normal, position.x, position.y, 0);
            break;
         case sf::Mouse::Right:
            addBomb(BombType::Dynamite, position.x, position.y, 0);
            break;
         case sf::Mouse::Middle:
            addBomb(BombType::Skull, position.x, position.y, 0);
            break;
         default:
            break;
         }
      }

      for (auto& player : m_players)
      {
         player->event(event);
      }
   }

   void StateGame::update(float dt)
   {
      checkEnd();
      updateDestructions(dt);
      updateBombs(dt);
      updateExplosions(dt);
      updatePlayers(dt);
      updateUpgrades(dt);
      updateSounds();
   }

   void StateGame::checkEnd()
   {
      int alive_player_id = -1;
      for (int i = 0; i < (int)m_players.size(); ++i)
      {
         if (!m_players[i]->isDead())
         {
            if (alive_player_id != -1)
            {
               return;
            }
            alive_player_id = i;
         }
      }
      popState();
      pushState(StateID::END, alive_player_id);
   }

   void StateGame::updateDestructions(float dt)
   {
      for (auto destruction_it = m_destructions.begin(); destruction_it != m_destructions.end();)
      {
         destruction_it->update(dt);
         if (destruction_it->hasEnded())
         {
            destruction_it = m_destructions.erase(destruction_it);
         }
         else
         {
            ++destruction_it;
         }
      }
   }

   void StateGame::addDestruction(float x, float y)
   {
      AnimatedSprite animated_sprite = AnimatedSprite(
         Context::get()->resources.getTexture(TextureID::DESTRUCTION),
         sf::IntRect(0, 0, 64, 64), 0.1f, 3, false);
      animated_sprite.setPosition(sf::Vector2f(x, y));
      m_destructions.push_back(animated_sprite);
   }

   void StateGame::initializeBlocks()
   {
      sf::Vector2i board_size = sf::Vector2i(15, 15);
      sf::Vector2i left_top = sf::Vector2i(0, 0);
      sf::Vector2i right_top = sf::Vector2i(board_size.x - 1, 0);
      sf::Vector2i right_bottom = sf::Vector2i(board_size.x - 1, board_size.y - 1);
      sf::Vector2i left_bottom = sf::Vector2i(0, board_size.y - 1);

      float block_size = 32.f;
      for (int i = 0; i < board_size.y; ++i)
      {
         for (int j = 0; j < board_size.x; ++j)
         {
            addBlock(BlockType::Snowy, (float)i * block_size, (float)j * block_size);

            if ((i - 1) % 2 == 0 && (j - 1) % 2 == 0)
            {
               addBlock(BlockType::Icy, (float)i * block_size, (float)j * block_size);
            }
            else if (!((i == left_top.y && j == left_top.x) ||
               (i == left_top.y + 1 && j == left_top.x) ||
               (i == left_top.y && j == left_top.x + 1)
               ||
               (i == right_top.y && j == right_top.x) ||
               (i == right_top.y + 1 && j == right_top.x) ||
               (i == right_top.y && j == right_top.x - 1)
               ||
               (i == right_bottom.y && j == right_bottom.x) ||
               (i == right_bottom.y - 1 && j == right_bottom.x) ||
               (i == right_bottom.y && j == right_bottom.x - 1)
               ||
               (i == left_bottom.y && j == left_bottom.x) ||
               (i == left_bottom.y - 1 && j == left_bottom.x) ||
               (i == left_bottom.y && j == left_bottom.x + 1)))

            {
               int random_number = std::rand() % 100;
               if (random_number < 75)
               {
                  addBlock(BlockType::Woody, (float)(i * block_size), (float)(j * block_size));
               }
            }
         }
      }
   }

   void StateGame::addBlock(BlockType type, float x, float y)
   {
      m_blocks.push_back(std::make_shared<Block>(type, sf::Vector2f(x, y)));
   }

   void StateGame::updateBombs(float dt)
   {
      for (auto bomb_it = m_bombs.begin(); bomb_it != m_bombs.end();)
      {
         bomb_it->get()->update(dt);
         if (bomb_it->get()->hasExploded())
         {
            sf::Vector2f explosion_position = bomb_it->get()->getPosition();
            explosion_position.x -= 15;
            explosion_position.y -= 11;
            addExplosion(bomb_it->get()->getType(), explosion_position.x, explosion_position.y);
            auto& bomb_owner = m_players[bomb_it->get()->getPlayerId()];
            bomb_owner->setBombs(bomb_owner->getBombs() + 1);
            bomb_it = m_bombs.erase(bomb_it);
         }
         else
         {
            ++bomb_it;
         }
      }
   }

   void StateGame::addBomb(BombType type, float x, float y, int player_id)
   {
      auto& owner = m_players.at(player_id);
      if (owner->isDying() || owner->isDead() || owner->getBombs() <= 0)
      {
         return;
      }

      int random_number = std::rand() % 3;
      playSound((SoundID)((int)SoundID::BOMB0 + random_number));
      m_bombs.push_back(std::make_shared<Bomb>(type, sf::Vector2f(x, y), player_id));
      owner->setBombs(owner->getBombs() - 1);
   }

   void StateGame::updateExplosions(float dt)
   {
      for (auto& explosion : m_explosions)
      {
         explosion->update(dt);
         if (!explosion->hasEnded())
         {
            for (auto block_it = m_blocks.begin(); block_it != m_blocks.end();)
            {
               if ((*block_it)->getType() == BlockType::Woody && explosion->checkCollision(*block_it))
               {
                  sf::Vector2f destruction_position = block_it->get()->getPosition();
                  destruction_position.x -= 16;
                  destruction_position.y -= 16;
                  addDestruction(destruction_position.x, destruction_position.y);

                  static std::mt19937 generator(std::random_device{}());
                  const int roll = std::uniform_int_distribution<int>(0, 99)(generator);
                  const auto position = (*block_it)->getPosition();
                  if (roll < 15)
                  {
                     addUpgrade(UpgradeType::ADDITIONAL_BOMB, position.x, position.y);
                  }
                  else if (roll < 30)
                  {
                     addUpgrade(UpgradeType::BOMB_TYPE, position.x, position.y);
                  }
                  else if (roll < 45)
                  {
                     addUpgrade(UpgradeType::SPEED, position.x, position.y);
                  }
                  block_it = m_blocks.erase(block_it);
               }
               else
               {
                  ++block_it;
               }
            }

            for (auto upgrade_it = m_upgrades.begin(); upgrade_it != m_upgrades.end();)
            {
               if (upgrade_it->get()->isDestructible() && explosion->checkCollision(*upgrade_it))
               {
                  upgrade_it = m_upgrades.erase(upgrade_it);
               }
               else
               {
                  ++upgrade_it;
               }
            }

            for (auto& player : m_players)
            {
               if (!player->isDying() && explosion->checkCollision(player))
               {
                  int random_number = std::rand() % 5;
                  playSound((SoundID)((int)SoundID::DEAD0 + random_number));
                  player->setDying(true);
               }
            }
         }
      }
   }

   void StateGame::addExplosion(BombType type, float x, float y)
   {
      m_explosions.push_back(std::make_shared<Explosion>(type, sf::Vector2f(x, y)));
      playSound(SoundID::EXPLOSION);
   }

   void StateGame::initializePlayers(int players)
   {
      if (players < 2 || players > 4)
      {
         throw std::runtime_error("StateGame::initializePlayers Wrong players number");
      }

      m_players.push_back(std::make_shared<Player>(0, sf::Vector2f(1.f, 1.f), *this));
      m_players.push_back(std::make_shared<Player>(1, sf::Vector2f(447.f, 447.f), *this));
      if (players > 2)
      {
         m_players.push_back(std::make_shared<Player>(2, sf::Vector2f(447.f, 1.f), *this));
      }

      if (players > 3)
      {
         m_players.push_back(std::make_shared<Player>(3, sf::Vector2f(1.f, 447.f), *this));
      }
   }

   void StateGame::updatePlayers(float dt)
   {
      for (auto& player : m_players)
      {
         player->update(dt);
      }
   }

   void StateGame::updateUpgrades(float dt)
   {
      for (auto& upgrade : m_upgrades)
      {
         upgrade->update(dt);
      }
   }

   void StateGame::addUpgrade(UpgradeType type, float x, float y)
   {
      m_upgrades.push_back(std::make_shared<Upgrade>(type, sf::Vector2f(x, y)));
   }

   void StateGame::updateSounds()
   {
      for (auto sound_it = m_sounds.begin(); sound_it != m_sounds.end();)
      {
         if (sound_it->get()->getStatus() != sf::SoundSource::Status::Playing)
         {
            sound_it = m_sounds.erase(sound_it);
         }
         else
         {
            ++sound_it;
         }
      }
   }

   void StateGame::playSound(SoundID id)
   {
      auto sound = std::make_shared<sf::Sound>();
      sound->setBuffer(Context::get()->resources.getSound(id));
      sound->play();
      m_sounds.push_back(sound);
   }
}
