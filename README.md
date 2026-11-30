** Public Water Distribution System **              
-----------------------------------------------
Scenario 6: Public Water Distribution

** Project Description **
The Public Water Distribution System is a C++ console-based project that is design to help a water distinct manage its service requests, water distribution assets, and field operations. The system focuses on organizing maintenance requests according to urgency, managing water district assets, and to identify routes between different service location.

** Problem Statement **
Water distinct personnel may experience difficulties when managing maintenance request and monitoring water distribution assets. Urgent problems such as major water leaks needs to be prioritized to ensure that they are handled before routine tasks. This project shows how data structures and algorithms can help to organize service request, locate assets, and to determine routes efficiently.

** Intended Users **
- Water District Field Dispatchers
- Water District Maintenance Personnel
- Water District Asset Managers
- Water District Administrators

** General Objective **
To design and to implement a C++ Public Water Distribution Management System that uses an appropriate data structures and algorithms.

** Specific Objective **
- Asset Management (Binary Search Tree): Organize and manage water distribution asset records using a Binary Search Tree (BST), allowing asset insertion, searching, and ordered listing.
- Asset Lookup (Hash Table): Provide efficient asset searching through asset IDs and handle collisions when different IDs share the same starting bucket.
- Service Request Management (Binary Heap): Organize maintenance requests according to urgency levels, processing higher-urgency requests first. Requests with equal urgency must follow their recorded arrival order (FIFO).
- Route Management (Graph and BFS): Represent the seven service locations using a graph adjacency list and use Breadth-First Search (BFS) with a FIFO queue to find routes with the fewest road links.
- Asset Reporting (Sorting): Arrange asset records by name and then by ID to generate an organized equipment report.
- Dispatch Management: Preview pending requests, identify the route to the asset location, process reachable requests, and update the corresponding asset status after dispatch.
- Testing and Benchmarking: Perform acceptance tests (T1–T9) and evaluate the correctness and performance of the system's data structures and algorithms.

** Features **
- Asset Index Management: Uses a Binary Search Tree to organize asset records and support ordered asset listing.
- Fast Asset Lookup: Uses a Hash Table to locate assets through their IDs while handling hash collisions.
- Urgency-Based Request Queue: Uses a Binary Heap to prioritize maintenance requests. Higher urgency levels are processed first, while equal-priority requests follow FIFO order.
- Route Finding: Uses a Graph adjacency list and BFS FIFO queue to identify the shortest route between connected service locations.
- Unreachable Location Handling: Detects isolated destinations and keeps the corresponding service request pending when no route is available.
- Request Dispatching: Removes the correct pending request and updates the asset's service status after successful dispatch.
- Sorted Equipment Report: Displays asset records sorted by name and then by ID.
- Input Validation: Handles invalid menu inputs, incorrect IDs, invalid urgency levels, and attempts to process an empty heap.
  
----------------------------------------------------------------------------------
** Team **
----------------------------------------------------------------------------------
| Member | Role |
|---|---|
| Mier, Ronamae | Asset Index Lead (BST & Hash Table) |
| Serdenia, Sheayla Rihanna A. | Request Heap Lead (Binary Heap) |
| De Pedro, Precious Mae M. | Route Lead (Graph & BFS) |
| Cunanan, Jhoey | Integration Lead (Main Program, Menu, & Sorting) |
| Quintela, Nicole M. | QA / Documentation Lead (Testing and Documentation) |

  







