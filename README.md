# QComb

## Introduction

QComB is Communication hub to the QHive. It connects to the computer via Serial communication, interprets and forwards command to the QBeeTs via ESP-NOW. Some message redundancies are put in place to guarantee stable serial connection (To be improved). When you want to connect to a QBeeT, you need to have a QComB to allow wireless, decentralized communications with those.

## Repository structure

The totality of the code of QComb is found in the folder \src. Here the \main.cpp run the initial setup of the device and the internal loop is used for the serial connection. 

## Getting started
This framework it has been built to speed up the depolyment of hardware for physics experiments. In this sense the level of interaction you will need to have at this level is really minimal. 
The prerequirement for this project to be flashed into the microcontroller (M5AtomS3 or M5AtomS3R) correctly is to have an up-to-date version of Visual Studio Code installed with C++ and PlatformIO plugins. To use it after having flashed the microcontroller, press the button screen after connecting USB.

## Project status
For the moment, the core infrastructure of the QComb is in place. Serial communication can be established between the microcontroller and the QHive and the communication are stable over thousands of messages. The command are parsed and sent to the QBeeTs. Multiple QBeeTs can be connected to the same QComb (up to 6 devices).

Further improvement in the stability of the serial communication and additional Quality-of-Life (QoL) improvements are forseen in the coming future.
