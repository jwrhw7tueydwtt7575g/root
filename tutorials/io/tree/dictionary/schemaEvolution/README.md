# Reading three generations of a detector event

This example writes three ROOT files with different definitions of the same
classes. The newest executable reads all three and checks the coordinates
and energies of both hits in each track. Each executable runs in a separate
process so that only one dictionary for each class is loaded at a time.

| Class | Version 1 | Version 2 | Version 3 |
| --- | --- | --- | --- |
| Position | Cartesian coordinates | Radius, azimuth and polar angle | Radius, azimuth and pseudorapidity |
| Hit | Energy | Energy and transverse energy, both miscalibrated | Corrected transverse energy |
| Track | Vector of hits | Vector of owned pointers | Owned array with an explicit count |

## Run the example

From this directory, with ROOT on your path, run the following in a Unix shell.
Use a new build directory because the examples recreate their output files.

```sh
(
set -e
mkdir build
cd build
for v in 1 2 3; do
   rootcling -f Dict$v.cxx -DSCHEMA=$v ../Event.hxx ../LinkDef.h
   c++ -DSCHEMA=$v ../check.cxx Dict$v.cxx $(root-config --cflags --libs) -o check$v
   ./check$v
done
)
```

## How the read rules work

[Event.hxx](Event.hxx) uses the same version number for all three classes
to keep the example short. In an application, increment the version in
`ClassDefNV` for each class whose persistent layout changes. Pass the same
definitions to the dictionary generator and the compiler.

Each `#pragma read` in [LinkDef.h](LinkDef.h) selects a source class and
an on-disk version. The `source` declarations give access to the old
members through `onfile`. The `target` list names the members the rule
fills. ROOT copies compatible unchanged members such as the version 2
radius and azimuth automatically.

The version 1 position rule converts Cartesian coordinates to the current
representation. The hit rule then uses the converted base class through
`newObj->eta` to compute transverse energy. Only the version 2 hit rule
applies the calibration factor of 1.3. The sample assumes nonzero
transverse radius.

The track rules receive hits converted to the current layout. They copy
them into the counted array and release the old, individually owned hits
in the pointer case. This assumes distinct, non-null pointers. The writer
also stores one standalone hit so that the file contains the element and
base class streamer information needed to interpret older data.
