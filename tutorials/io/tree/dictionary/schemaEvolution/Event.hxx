#pragma once

#include <Rtypes.h>
#include <algorithm>
#include <cmath>
#include <vector>

struct Position {
#if SCHEMA == 1
   double x = 3., y = 4., z = 12.;
#elif SCHEMA == 2
   double r = 13., phi = std::atan2(4., 3.), theta = std::atan2(5., 12.);
#else
   double r = 0., phi = 0., eta = 0.;
#endif
   ClassDefNV(Position, SCHEMA);
};

struct Hit : Position {
#if SCHEMA == 1
   double energy = 26.;
#elif SCHEMA == 2
   double energy = 20., transverse = 20. * 5. / 13.;
#else
   double et = 0.;
   double Energy() const { return et * std::cosh(eta); }
#endif
   ClassDefNV(Hit, SCHEMA);
};

struct Track {
#if SCHEMA == 1
   std::vector<Hit> hits;
#elif SCHEMA == 2
   std::vector<Hit *> pointers;
   ~Track()
   {
      for (auto hit : pointers)
         delete hit;
   }
#else
   int count = 0;
   Hit *array = nullptr; //[count]
   ~Track() { delete[] array; }
#endif
   Track() = default;
   Track(const Track &) = delete;
   Track &operator=(const Track &) = delete;

   ClassDefNV(Track, SCHEMA);
};
