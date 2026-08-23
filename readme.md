# Urban Flow AI Engine
Urban Flow AI Engine is a natural language-driven city routing and traffic analysis tool. It allows users to ask plain English questions about road networks, automatically translates those queries into advanced graph algorithms, processes them in a high-performance C++ backend, and returns a plain English explanation of the results.

## Architecture & Components:

 This project bridges the gap between large language models and highly optimized C++ graph processing:
1) ***LLM Agent (agent.py)*** : Uses the Gemini API (google-genai) to parse user questions, select the appropriate algorithm, extract map landmarks, and explain the raw JSON results.
2) ***C++ Core (engine.cpp)***: A high-performance graph processing engine that executes routing and flow algorithms. It relies on the nlohmann::json library to parse inputs and format outputs.
3) ***Process Bridge (engine.py)***: Manages the communication between Python and the compiled C++ binary by piping JSON data directly through stdin and stdout via the subprocess module.
4) ***OpenStreetMap Integration (osm_to_engine.py)***: Downloads real-world city street data using OSMnx and synthesizes road capacities based on standard highway classifications.

## Graph Processing & Algorithm:
 At its core, Urban Flow AI Engine models the city as a complex mathematical graph, translating physical streets into nodes, edges, weights, and capacities.
 Real-World to Graph Conversion (Python)
 Before the C++ engine can run any calculations, the physical city must be downloaded and translated into a math-friendly format:
1) ***OSMnx Extraction***: The project uses osmnx to download a bounded area of a city's street network, where intersections become graph nodes and roads become edges.
2) ***Dense ID Remapping***:
    OpenStreetMap uses massive, non-sequential integers for node IDs. The script compresses these down to a dense 0 to n-1 index so the C++ engine can use hyper-fast vectors instead of slow hash maps.
4) ***Synthetic Capacities***: To analyze traffic flow, the engine estimates the maximum vehicles-per-hour a road can handle. It looks at the OSM highway tag and lane counts, assigning capacities ranging from 2,000 vehicles/lane for motorways down to 200 vehicles/lane for living streets.
5) ***Edge Weights***: Physical road length (in meters) is extracted directly from OSM data to serve as the edge weight for distance-based routing.

## Implemented Algorithms:
Depending on what the user asks the LLM, the engine routes the graph through one of three specific algorithms:
1) ### Dijkstra's Algorithm (Shortest Route):
   Mechanism: Uses a priority queue to explore the graph based on edge weights (meters), guaranteeing the absolute shortest physical driving path between the         source and target.
2) ### Dinic's Algorithm (Maximum Traffic Flow):
   Use Case: "How much traffic can the roads between these two locations handle?".
   
   Mechanism: An advanced maximum-flow algorithm. It uses Breadth-First Search (BFS) to build a "Level Graph," and then uses Depth-First Search (DFS) to push         "blocking flows" of vehicles through the residual graph until no more traffic can be sustained.
4) ### Min-Cut (Traffic Bottlenecks):
   Use Case: "Where does congestion occur?" or "Which roads are the critical bottlenecks?".
   
   Mechanism: Identifies the exact "cut" of roads that act as the choke point restricting the entire city's traffic capacity.

## Setup & Installation
To run this project locally, you will need a Python environment and a C++ compiler.
1) ***Install Python Dependencies***:
   
2) ***Install the required packages using pip***:
``pip install osmnx google-genai``.

3) ***Compile the C++ Engine***:

Compile engine.cpp into an executable in the project folder. You must use a compiler that supports C++17.
`` g++ -O2 -std=c++17 engine.cpp -o engine.exe``.

4) ***Set Environment Variables***:
Set the GOOGLE_API_KEY environment variable so the Python agent can authenticate with Gemini.

## Usage & Configuration:
***Interactive Mode***
Run the main agent to launch the interactive terminal loop:

python agent.py
***Direct Engine Testing***
To test the C++ backend directly without making API calls to Gemini, you can run the bridge file:
This executes a suite of hardcoded JSON graph tests against the compiled binary and prints the outputs. You can also write custom test scripts using geographic coordinates to find nearest nodes directly via OSMnx.
        

