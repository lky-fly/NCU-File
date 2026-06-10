F:

cd C:\PX4PSP\FlightGear 2016.1.2

SET FG_ROOT=C:\PX4PSP\FlightGear 2016.1.2\data

START .\\bin\fgfs.exe --fdm=null --native-fdm=socket,in,30,localhost,5502,udp    --aircraft=pa28-161 --fog-fastest --disable-clouds --start-date-lat=2004:06:01:09:00:00 --disable-sound --in-air --airport=KSFO --runway=10L --altitude=7224 --heading=113 --offset-distance=4.72 --offset-azimuth=0  
