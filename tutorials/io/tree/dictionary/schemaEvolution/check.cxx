#include "Event.hxx"
#include <TFile.h>
#include <TString.h>
#include <cassert>
#include <memory>

int main()
{
   Track track;
   Hit single;
#if SCHEMA == 1
   track.hits.resize(2);
   track.hits[1].energy *= 2.;
#elif SCHEMA == 2
   track.pointers = {new Hit, new Hit};
   track.pointers[1]->energy *= 2.;
   track.pointers[1]->transverse *= 2.;
#else
   track.count = 2;
   track.array = new Hit[2];
   single.r = 13.;
   single.phi = std::atan2(4., 3.);
   single.eta = std::asinh(12. / 5.);
   single.et = 10.;
   track.array[0] = track.array[1] = single;
   track.array[1].et *= 2.;
#endif
   {
      TFile out(Form("track%d.root", SCHEMA), "RECREATE");
      // Also persist the element schema independently of the collection.
      out.WriteObject(&single, "hit");
      out.WriteObject(&track, "track");
   }
#if SCHEMA == 3
   for (int version = 1; version <= 3; ++version) {
      TFile in(Form("track%d.root", version));
      std::unique_ptr<Track> result{in.Get<Track>("track")};
      assert(result && result->count == 2);
      for (int i = 0; i < result->count; ++i) {
         const auto &hit = result->array[i];
         assert(std::abs(hit.r - 13.) < 1.e-10);
         assert(std::abs(hit.phi - std::atan2(4., 3.)) < 1.e-10);
         assert(std::abs(hit.eta - std::asinh(12. / 5.)) < 1.e-10);
         assert(std::abs(hit.Energy() - 26. * (i + 1)) < 1.e-10);
      }
   }
#endif
}
