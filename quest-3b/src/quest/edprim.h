#ifndef EDPRIM_H
#define EDPRIM_H

#define  PRIM_CUBE      1
#define  PRIM_TETRA     2
#define  PRIM_CYLINDER  3
#define  PRIM_SPHERE    4
#define  PRIM_TEXRECT   5
#define  PRIM_NPRISM    6
#define  PRIM_PYRAMID   7
#define  PRIM_DODEC     8
#define  PRIM_ICOS      9
#define  PRIM_BUCKY    10
#define  PRIM_TORUS    11

/*
Note: Be careful when calling this from outside edprim.c .
*/
struct brush_s *AddBrush(int type,int x,int y,int z,
   float info1,float info2,float info3,float info4);

#endif

