# Project Title: Train Reservation system Console in C

This project mainly focusses on creating a basic user console for train reservation system. This project involves terminal based ticket console in C which handles the multi user authentication for administrators, operators and passengers by having their login details in a text file. This also handles the train routing and scheduling details using 2 text files in the system and display them when requested. 

## Features:
1. Multi user authentication system
* Administrators: Can add operator's username and password into the system and can view the trains added by the operators
* Operators: Can add train details
* Passengers: Can view train details added by the operators
* The login information and roles are specified in a text file userlogin.txt

2. Train Information 
* Users with role "Operator" can only add train details into the system and the admin and passenger can only view them.
* The train details are Train Number, Number of tickets in train, Train Name, Source Station, Destination Station, Departure Time, Arrival Time, No. of stations (only up to 10 stations can be added), and each station should contain Station Name, Arrival Time, and Departure Time at the station.
* All these train details gets stored and retrieved using the text file traindetails.txt 
* All the route details gets stored and retrieved using the text file routedetails.txt which is paired with train number to differentiate it

## Built With 
* Language: C
* Compiler: GCC compiler on Windows
* IDE used: Visual Studio Code and Codeblocks

## Getting Started
Follow the below steps to set up and run this project locally on your machine.

### Pre-requisites
Please make sure you have a C compiler like GCC installed in your machine.

### Setup
* Download the code to your local repository
* Have the C code, and the text files (userlogin.txt, traindetails.txt and routedetails.txt) in the main repository folder
* Userlogin.txt file has to be loaded with basic login credentials (at least 1 admin and 1 passenger is mandatory). Operators can be added by the admin while code run.
* Optionally, the files traindetails.txt and routedetails.txt can be added. If preferred not to add, the code will create them when a new train is getting added by the operator during code run
* Run the code using the terminal by running these commands one by one 
	gcc Train_File.c -o Train_File
	./Train_File
* Using VS code, you can run the code directly using run in the integrated terminal (making sure GCC compiler is already installed)

### Code Run Example:
* When the program is run, type 1 to login.
* Enter the admin credentials and make sure you see login message.
* Type 1 again to add operator credentials
* Type 2 to view the train details (will display empty table if the file does not exist or contains no data)
* Type 3 to log out
* Type 1 and login using operator credentials
* Type 1 to add train and enter valid details for train and route
* Type 2 to log out
* Type 1 and login using passenger credentials
* Type 1 to display all the trains
* Type 2 to log out
* Type 2 to exit the code

## License
Distributed under the MIT License. See LICENSE for more information.
