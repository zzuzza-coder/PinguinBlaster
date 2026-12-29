#pragma once

namespace bb
{
   class Updatable
   {
   public:

      virtual void update(float dt) = 0;
   };
}
