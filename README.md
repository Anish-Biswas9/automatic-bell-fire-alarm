# Automatic Bell with Fire Alarm System

An Arduino Uno system that rings a college bell at fixed times and raises an alarm if it detects high temperature or flame. It removes the need to ring the bell by hand.

College team project. I built the circuit and wrote the firmware.

## Features

- Rings the bell automatically for 5 seconds at each scheduled time, using a real-time clock
- Raises a fire alert if the temperature goes above 45 °C or the flame input crosses its threshold
- Fire alert has priority: the bell relay turns off, the buzzer sounds continuously and the fire LED lights up
- Shows the time, temperature and status (BELL or FIRE) on a 16x2 LCD

## Components

- Arduino Uno
- DS1307 RTC module
- 16x2 I2C LCD
- NTC temperature sensor
- Potentiometer (stands in for a flame sensor in the simulation)
- Relay module
- Buzzer, LED and resistor

## Pin connections

| Part | Arduino pin |
|---|---|
| Temperature sensor | A0 |
| Flame input | A1 |
| Fire LED | D7 |
| Buzzer | D8 |
| Relay | D9 |
| LCD and RTC (SDA, SCL) | A4, A5 |

## Bell schedule

09:30, 10:20, 11:10, 12:00, 12:50, 13:40, 14:30, 15:20, 16:10, 18:58

## How to run

1. Open the Wokwi project: https://wokwi.com/projects/442551987058316289
2. Start the simulation.
3. Raise the temperature or turn the potentiometer to trigger the fire alert.

## Limitations

- Bell times are fixed in the code, so changing them needs a re-upload
- A failed temperature reading is not reported as an error
- The bell also rings on holidays and weekends
