# Custom ESP32 MIDI Footswitch
This is a simple midi footswitch hacked up the day before a gig. Sends MIDI CC messages over serial. 
## Front Side
![](pictures/front.jpeg)

## Scuffed back side
![](pictures/back.jpeg)
you can find other pictures in the pictures folder

--

There are 7 buttons, one of them is a shift button. Pressing shift toggles it into 'shift mode' where you get 6 other CC numbers to use.
The default CC numbers used are 102 through 113.

There is a TRS input on the side to plug in an expression pedal. The one I use is a M-Audio EX-P.

The enclosure is made with [MakerCase](https://www.makercase.com/) and hot glued on the inside.


## PC side configuration
The ESP32 is not recognized as a MIDI device, so I had to send MIDI messages over serial.
[Hairless Midi](https://projectgus.github.io/hairless-midiserial/) reads the midi messages over serial and routes it to [LoopMIDI](https://www.tobias-erichsen.de/software/loopmidi.html).
