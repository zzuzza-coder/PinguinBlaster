#include "../inc/Resources.h"

namespace bb
{
   constexpr const char* DATA = "data/";

   Resources::Resources()
   {
      load();
   }

   const sf::Font& Resources::getFont(FontID id) const
   {
      return m_font_manager.get(id);
   }

   const sf::Texture& Resources::getTexture(TextureID id) const
   {
      return m_texture_manager.get(id);
   }

   const sf::SoundBuffer& Resources::getSound(SoundID id) const
   {
      return m_sound_manager.get(id);
   }

   void Resources::load()
   {
      loadFonts();
      loadTextures();
      loadSounds();
   }

   void Resources::loadFonts()
   {
      m_font_manager.load(FontID::PIXEL, (std::string(DATA) + "fonts/Pixel.ttf").c_str());
   }

   void Resources::loadTextures()
   {
      m_texture_manager.load(TextureID::PENGUIN0, (std::string(DATA) + "textures/penguin0.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN1, (std::string(DATA) + "textures/penguin1.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN2, (std::string(DATA) + "textures/penguin2.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN3, (std::string(DATA) + "textures/penguin3.png").c_str());
      m_texture_manager.load(TextureID::BOMBS, (std::string(DATA) + "textures/bombs.png").c_str());
      m_texture_manager.load(TextureID::EXPLOSIONS, (std::string(DATA) + "textures/explosions.png").c_str());
      m_texture_manager.load(TextureID::BLOCKS, (std::string(DATA) + "textures/blocks.png").c_str());
      m_texture_manager.load(TextureID::DESTRUCTION, (std::string(DATA) + "textures/destruction.png").c_str());
      m_texture_manager.load(TextureID::UPGRADES, (std::string(DATA) + "textures/upgrades.png").c_str());
   }

   void Resources::loadSounds()
   {
      m_sound_manager.load(SoundID::UPGRADE, (std::string(DATA) + "sounds/upgrade.ogg").c_str());
      m_sound_manager.load(SoundID::EXPLOSION, (std::string(DATA) + "sounds/explosion.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD0, (std::string(DATA) + "sounds/dead0.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD1, (std::string(DATA) + "sounds/dead1.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD2, (std::string(DATA) + "sounds/dead2.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD3, (std::string(DATA) + "sounds/dead3.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD4, (std::string(DATA) + "sounds/dead4.ogg").c_str());
      m_sound_manager.load(SoundID::CALL0, (std::string(DATA) + "sounds/call0.ogg").c_str());
      m_sound_manager.load(SoundID::CALL1, (std::string(DATA) + "sounds/call1.ogg").c_str());
      m_sound_manager.load(SoundID::CALL2, (std::string(DATA) + "sounds/call2.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB0, (std::string(DATA) + "sounds/bomb0.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB1, (std::string(DATA) + "sounds/bomb1.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB2, (std::string(DATA) + "sounds/bomb2.ogg").c_str());
   }
}
