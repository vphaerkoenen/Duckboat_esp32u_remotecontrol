# Operation Duckboat (controller)

This is readme for operation duckboat, project that contains 3d-printed, remote controlled boat and controller. This document is for controller, you can find boat repo at https://github.com/vphaerkoenen/Duckboat_esp32u_boat.git. Both uses esp32u-boards and esp-now -protocol for communication.

In controller i used 3.7v 18650 batteries in series and LM2596 feeds esp32 5v pin. Firstly i meant to use batteries in parallel but feeding esp 5v pin with underpowered 18650 is propably bad idea. This setup seems to work just fine, usually it is boat battery which forces you to have battery charging break.

I printed also controller using PETG-filament.

Parts list:
-	esp32u
-	6dbi external antenna with 15cm cord
-	LM2596 buck converter
-	3 * 10K resistors in voltage divider for battery level measurement
-	2 * 3.7v 18650 batteries
- 	2 * HW504 joysticks(i removed original pins from left one, soldered wires on back side and secured with glue. Looks bit 
    home made)
-	pieces of copper plate for battery slot and for antenna mounting
-	1.5mm^2/soldered arduino jumper wires for smaller lines and few small solid copper lines between esp/lm2596 pins.
    Check wiring at https://app.cirkitdesigner.com/project/749a0ce0-2f3e-41f2-bda5-0725eb27bc24
-	low amperage blade fuse for esp32 feed
-	spring for cover push button (7mm diameter)
-	screws and zip ties

![Duckboat controller](operation_duckboat_controller_images/IMG-20260305-WA0005.jpeg)
![Duckboat controller](operation_duckboat_controller_images/IMG_20260326_160104.jpg)
![Duckboat controller](operation_duckboat_controller_images/IMG_20260428_182130.jpg)
![Duckboat controller](operation_duckboat_controller_images/IMG_20260529_191250.jpg)
![Duckboat controller](operation_duckboat_controller_images/IMG_20260601_142638.jpg)
![Duckboat controller](operation_duckboat_controller_images/IMG_20260527_162620.jpg)
![Duckboat controller](operation_duckboat_controller_images/operation_duckboat_controller_circuit_image.png)
