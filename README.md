
# CS 300 – Data Structures and Algorithms

## Cole Hudak

### What was the problem you were solving in the projects for this course?

The purpose of these projects was to develop a course advising program for ABC University. The program needed to allow academic advisors to load course information from a CSV file, display courses in alphanumeric order, and search for individual courses and their prerequisites. I also needed to determine which data structure would be the most efficient for meeting these requirements.

### How did you approach the problem?

I started by creating pseudocode and comparing vectors, hash tables, and binary search trees. I evaluated the runtime and memory requirements of each structure before deciding to use a sorted vector. Understanding data structures was important because each structure handles searching, inserting, and organizing information differently.

### How did you overcome any roadblocks you encountered?

One challenge I encountered was making sure the program correctly loaded and validated course information. Some courses had multiple prerequisites, while others had none. I addressed this by storing prerequisites in a separate vector within each course object and validating them after all courses were loaded. I also tested the program using different menu selections, invalid inputs, and course numbers to make sure everything worked correctly.

### How has your work on this project expanded your approach to designing software and developing programs?

This project helped me understand the importance of planning before writing code. Comparing different data structures and analyzing their performance allowed me to make a more informed decision about how to develop the program. Moving forward, I will spend more time considering how users will interact with a program and how those interactions affect the efficiency of my design.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

Throughout this course, I became more comfortable separating my code into smaller functions that each serve a specific purpose. For example, I created separate functions for loading courses, searching for courses, and displaying course information. I also used descriptive variable names, consistent formatting, and comments throughout my code. These practices make it easier to troubleshoot problems and make future changes without having to rewrite the entire program.
