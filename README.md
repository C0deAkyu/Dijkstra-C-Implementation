# Dijkstra's Algorithm Implementation In C

Just a repository for my implementation of the Dijkstra searching algorithm to find the least weighted path from a given graph. 
Unfortunatly, this was written in C :( But anyways it's just for me practicing C, please do not use this implementation for an actual use case as it is unoptimized.

Reading graph data is done from a graphData[n].txt file. It is written in a custom made format of [Node]:[Edge Weight]:[End Node], each edge is on a new line, and in the testData i separated each base node by a white space line for clarity as this is supported by the parser. 

The parser reads the lines sequentailly using `fgets`. The parser however is limited because i made it in a rush and therefore requires 2 character long digits to parse correctly so a weight of 4 needs to be written out as '04'. I am planning to come back to this and rework the parser tho :)

Here is an example of a simple 4 node diamond graph:

`A:05:B`\
`A:11:C`\
<br>
`B:05:A`\
`B:12:D`\
<br>
`C:11:A`\
`C:08:D`\
<br>
`D:12:B`\
`D:08:C`\
<br>
---
I also included my stack implementation as a directory as i needed it for this project. I will be planning to make a separate directory for all my C data structures and utilities in the future too! If you just read that then it means it's not out yet tho :(

### Usage

The `char* filePath[50]` must be changed to the correct file path to read graph data from, by default, it reads from an example test data graph.
<br>
Additionally, `const int graphSize` must be changed to match the amount of nodes present in the graph. 
<br>
The target letter will be prompted for when executing the program.

### Extra Info

Complied on GCC Version: `(Debian 12.2.0-14+deb12u1)`
<br> 
DEBIAN IS NOT MY MAIN SYSTEM, (i use arch btw) I made this on a VM.


