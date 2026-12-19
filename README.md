# coms3930-final_project
GitHub Repo for Final Project


<img width="720" height="404" alt="Adobe Express - IMG_0012" src="https://github.com/user-attachments/assets/2729cce2-7d4d-4c3c-9704-8cc2523db27c" />
For the final project, we created an open-ended instrument controlled through hand movement, detected by ultrasonic distance sensors with ESP32s. Each board has its own Arduino sketch depending on its role (sender or host) and they communicate with each other through ESP-NOW. The audio implementation is done through the Processing script, which receives serial communication from the host ESP32 with sensor data from both boards and plays the note based on the hand/object placement in relation to the ultrasonic sensor.  

The Enclosure.stl corresponds to our custom enclosure for the project. It was inspired by arcade machines, referencing Taiko-no-Tatsujin from our Module 3 and our initial reference for this project. It was 3D printed using 0.2mm draft quality with tree support and 15% grid pattern infill.

The wiring is minimal and only requires connecting the ultrasonic sensor pins to the ESP32. For the Trig and Echo pins, they don't have to be exactly the same as shown below, but they have to be analog pins:
<img width="713" height="423" alt="sized_schem_final_project" src="https://github.com/user-attachments/assets/a27e7d6f-ac94-43b4-b9fa-3718c2edf603" />
