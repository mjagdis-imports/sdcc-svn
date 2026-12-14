/* Eliminating a dead store through a pointer left a stale operand use
   bit behind, which triggered an internal error in generalized constant
   propagation (wassert failure in optimizeNarrowOpNet). */
#include <testfwk.h>

typedef struct Sprite
{
  signed char speedX;
  signed char speedY;
} Sprite;

typedef struct Player
{
  Sprite sprite;
} Player;

static Player player;

static void
adjust (void)
{
  Sprite *p_sprite = &(player.sprite);

  if (p_sprite->speedY < 0)
    {
      p_sprite->speedY += 1;

      if (p_sprite->speedY > 0)
        p_sprite->speedY = 0;
    }
  else
    {
      p_sprite->speedY -= 1;

      if (p_sprite->speedY < 0)
        p_sprite->speedY = 0;
    }
}

void
testBug4273 (void)
{
  int i;

  for (i = -128; i < 128; i++)
    {
      signed char expected;

      player.sprite.speedX = 0;
      player.sprite.speedY = (signed char) i;

      if (i < 0)
        expected = (signed char) (i + 1); /* i + 1 <= 0, so no clamping */
      else if (i == 0)
        expected = 0; /* -1 is clamped to 0 */
      else
        expected = (signed char) (i - 1);

      adjust ();

      ASSERT (player.sprite.speedY == expected);
      ASSERT (player.sprite.speedX == 0);
    }
}
