Complete the table below with your results, and then fill in the final two sections at the end.

Please do not edit or remove table or section headings, as the autograder script uses these to
locate the start and end of the table.

Each row of the table will be split into columns using the Python "split()" method. Therefore,
- fill in each column with values;
- only use whitespace between columns;
- do not add any non-numeric characters (which would cause the value to be read as zero);
- do not worry if your columns are not perfectly aligned.

For the parallel speed-up S, please note that:
- the time you should use is already output by the provided code;
- take as the serial execution time the time output by the code when run with a single process.
  Hence, the speed-up for 1 process in the table below must be 1.00.


No. Machines:   Total No. Processes:     Mean time (average of 3 runs) in seconds:        Parallel speed-up, S:
=============   ====================     =========================================        =====================
1                       1                0.                                          1.00
1                       2                0.32169                                          1.25                      
1                       4                0.35081                                          1.15                                                     
1                       8                0.34808                                          1.15                                    
2                       16               0.15692                                          2.56                                                              
2                       32               0.14016                                          2.87                                                   

Please state the number of cores per machine (for Bragg 2.05, this is typically 12):

A brief interpretation of your results:
The runtime for processes 1-8 did not decreases as expected, hovering around the same results of ~1.2 with little speed up, but
for processes 16 and 32, the speed up was over double at 2.56 and 2.87. This showcases a somewhat linear scale. 
