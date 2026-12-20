#ifdef __ROOTCLING__
#pragma link C++ class Position+;
#pragma link C++ class Hit+;
#pragma link C++ class Track+;
#pragma link C++ class std::vector<Hit>+;
#pragma link C++ class std::vector<Hit *>+;

#if SCHEMA == 3
#pragma read sourceClass="Position" version="[1]" targetClass="Position" \
   source="double x; double y; double z" target="r,phi,eta" \
   code="{ double rho = std::hypot(onfile.x, onfile.y); \
           r = std::hypot(rho, onfile.z); phi = std::atan2(onfile.y, onfile.x); \
           eta = std::asinh(onfile.z / rho); }"
#pragma read sourceClass="Position" version="[2]" targetClass="Position" \
   source="double theta" target="eta" \
   code="{ eta = -std::log(std::tan(onfile.theta / 2.)); }"
#pragma read sourceClass="Hit" version="[1]" targetClass="Hit" \
   source="double energy" target="et" \
   code="{ et = onfile.energy / std::cosh(newObj->eta); }"
#pragma read sourceClass="Hit" version="[2]" targetClass="Hit" \
   source="double transverse" target="et" \
   code="{ et = 1.3 * onfile.transverse; }"
#pragma read sourceClass="Track" version="[1]" targetClass="Track" \
   source="std::vector<Hit> hits" target="count,array" \
   code="{ count = onfile.hits.size(); delete[] array; array = new Hit[count]; \
           std::copy(onfile.hits.begin(), onfile.hits.end(), array); }"
#pragma read sourceClass="Track" version="[2]" targetClass="Track" \
   source="std::vector<Hit*> pointers" target="count,array" \
   code="{ count = onfile.pointers.size(); delete[] array; array = new Hit[count]; \
           for (int i = 0; i < count; ++i) { array[i] = *onfile.pointers[i]; delete onfile.pointers[i]; } }"
#endif
#endif
