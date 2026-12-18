# CS300-Portfolio
CS 300 Data Structures and Algorithms Portfolio
Gysella Martin

# Included files
Project One Analysis: Runtime tables, Big O evaluation, memory comparison, and data structure recommendation.
Project Two Program: ProjectTwo.cpp C++ advising program using a Binary Search Tree.

# Reflection
The Computer Science department at ABCU needed a console program for academic advisors. Advisors needed a simple tool to load course data from a comma separated 
text file. The program had to print all courses in alphanumeric order. It also had to find any single course and display its title and prerequisites.

I started by writing pseudocode in Project One before writing any C++ code. I designed solutions for three data structures. Those were a vector, a hash table, and 
a binary search tree. Then, I built runtime charts to find the worst-case Big O cost for loading the file into each structure. I also compared memory use and 
search speed across all three options. Based on that analysis I chose the binary search tree for Project Two and wrote ProjectTwo.cpp from that design.

Choosing the right data structure changes how fast a program runs and how much memory it uses. A vector uses little memory and loads in O(n) time. However it does 
not keep courses sorted and searching takes O(n) time. A hash table gives fast O(1) average searches. However it scatters courses across buckets and uses extra 
memory for empty slots. A binary search tree keeps courses sorted as they load. It uses memory only for real courses and searches in O(log n) average time. 
Comparing them first helped me pick one structure that handles both sorting and searching cleanly.

I ran into several issues during design and coding. In Project One my prerequisite check did not catch a course that listed itself as a prerequisite. I fixed that 
by checking whether a prerequisite ID matched the current course ID before searching the tree. In C++ I learned that CSV files can carry hidden spaces and line 
ending characters. I added a small trim helper to clean each value and a toUpper helper so lowercase searches like csci400 still work. Another hurdle was a 
missing forward slash on a comment line in Visual Studio that caused many confusing build errors. Checking the very first build error in the Output window led me 
straight to the exact line so I could fix it.

This project taught me to plan carefully before I start coding. Writing pseudocode and comparing runtime charts early saved time during Project Two. I also 
learned to test edge cases like missing files, invalid menu entries, and courses with no prerequisites. Instead of jumping into code and fixing mistakes later I 
find its easier to map out the steps and data rules first.

My code became much easier to read once I broke tasks into small focused functions. Separating trim, toUpper, loadCourses, and printCourseInfo from the 
BinarySearchTree class keeps each part clear. I also removed duplicate Clear calls and unused syntax, so the program stays simple. Adding inline comments and 
cleaning up memory with delete bst before exiting makes the program easier to understand and update in the future.
