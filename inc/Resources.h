#pragma once

#include "ResourceManager.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace bb
{
   enum class FontID : int
   {
      PIXEL = 0
   };

   enum class TextureID : int
   {
      PENGUIN0 = 0,
      PENGUIN1,
      PENGUIN2,
      PENGUIN3,
      BOMBS,
      EXPLOSIONS,
      BLOCKS,
      DESTRUCTION,
      UPGRADES
   };

   enum class SoundID : int
   {
      UPGRADE = 0,
      EXPLOSION,
      DEAD0,
      DEAD1,
      DEAD2,
      DEAD3,
      DEAD4,
      CALL0,
      CALL1,
      CALL2,
      BOMB0,
      BOMB1,
      BOMB2
   };

   typedef ResourceManager<FontID, sf::Font> FontManager;

   typedef ResourceManager<TextureID, sf::Texture> TextureManager;

   typedef ResourceManager<SoundID, sf::SoundBuffer> SoundManager;

   class Resources final
   {
   public:
      Resources();

      const sf::Font& getFont(FontID id) const;
      const sf::Texture& getTexture(TextureID id) const;
      const sf::SoundBuffer& getSound(SoundID id) const;

   private:
      void load();
      void loadFonts();
      void loadTextures();
      void loadSounds();

      FontManager m_font_manager;
      TextureManager m_texture_manager;
      SoundManager m_sound_manager;
   };
}
