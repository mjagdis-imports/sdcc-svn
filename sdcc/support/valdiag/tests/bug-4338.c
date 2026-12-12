/* A compiler-generated copy can initialise a const aggregate. */
typedef struct { unsigned char x, y, z; } Plane;

#ifdef TEST1
/* Copy a const parameter into a const automatic object. */
extern unsigned char use (Plane);

unsigned char copy (const Plane plane)
{
  const Plane p = plane;
  return use (p);
}
#endif

#ifdef TEST2
/* Initialisation must leave the declared object const. */
unsigned char modify (const Plane plane)
{
  const Plane p = plane;
  p.y = 0; /* ERROR */
  return p.y;
}
#endif

#ifdef TEST3
/* A source-level pointer conversion still diagnoses the lost const. */
void *discard_const (const Plane *plane)
{
  return plane; /* WARNING */
}
#endif
