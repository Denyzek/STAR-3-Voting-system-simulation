This repository contains a reference implementation and simulation of the STAR-3 Voting System with Sigma-Correction (STAR-3σ), a novel electoral method proposed for the Chamber of Deputies of the Czech Republic.

The simulation utilizes modeled data based on the sociological grouping of Czech voters projected for 2025.

The code is written in czech.

Project Goal
The objective is to demonstrate how a multi-winner voting system (specifically 3-seat constituencies) can reduce political polarization by mathematically penalizing opinion extremes for the final seat allocation.

Mandate Allocation Mechanism

The system combines three distinct methods to allocate three seats within a single constituency:

1st Seat (Majority/Popularity): Standard STAR (Score Then Automatic Runoff). The candidate with the strongest overall support and head-to-head preference wins.

2nd Seat (Proportionality): Reweighted STAR method. The vote weight of voters who helped elect the first winner is mathematically reduced to allow for minority representation.

3rd Seat (Sigma Correction / Consensus): A unique algorithm designed to elect a stabilizer. The winner is determined by the highest Consensus Index (CI).

Mathematical Model: Sigma-Correction

For the third seat, the algorithm uses a formula that penalizes candidates who divide society (high standard deviation in scoring):

IK=μ−(k×σ)
Where:

μ (Mu) = Average score of the candidate.

σ (Sigma) = Standard deviation of the score (measure of polarization).

k = Penalty coefficient (set to 0.5 in this simulation).



Simulation Data (2025 Projection)
The program simulates the behavior of 160,000 voters divided into 6 realistic sociological clusters based on the Czech political spectrum:

Government Conservatives (SPOLU core)

Liberals (Pirates/STAN)

Mainstream Opposition (ANO core)

Radical Opposition (SPD)

Protest Right / Motorists

United Left (SOCDEM / Stačilo!)

Candidates included in the model: Andrej Babiš, Petr Fiala, Vít Rakušan, Ivan Bartoš, Tomio Okamura, Filip Turek, Jana Maláčová, and others.



How to Run
1. Compile the C++ Simulator

You will need g++ or any standard C++ compiler.

Bash
cd src
g++ main.cpp -o simulace
./simulace
On Windows, run simulace.exe.

The program will output the election progress to the terminal and generate a data.js file.

2. Visualize Results

To view the charts and detailed statistics:

Ensure that data.js (generated in step 1) is in the same directory as web/index.html.

Open web/index.html in any modern web browser.

Tech Stack
Backend: C++ (Standard Library, std::discrete_distribution for demographic modeling).

Frontend: HTML5, Chart.js (for data visualization).
