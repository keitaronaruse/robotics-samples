# Read me for max-cum-clear-min-length-path-given-neighbor-dijkstra.cpp

## Brief
- Find the shortest path for a given obstcle location by Dijkstra's algorithm implemented by priority_queue. 
- Nighbors and cost are given by an input file. 

## Input file
### File format
<pre>
K
C_1 Dv_1 Du_1
C_2 Dv_2 Du_2
...
C_K Dv_K Du_K
H W
S_v S_u
G_v G_u
M
Ov_1 Ou_1
Ov_2 Ou_2
...
Ov_M Ou_M
</pre>

### Constraints
- K: The number of negibors, integer, 1 <= K <= 10^6.
- C_k Dv_k Du_k: 
  - C_k: Cost of an action k, integer, 1 <= C_k <= 10^3. 
  - Dv_k: Delta vertical, interger -10^6 <= Dv_k = 10^6.
  - Du_k: Delta horizontal, interger -10^6 <= Du_k = 10^6. 
- H W: A height and width of workspace, integer,  1 <= H, W. H*W <= 10^6.
- S_v S_u: Start vertical and horizontal position, integer, 0 <= S_v < H, 0 <= S_u < W.
- G_v G_u: Goal vertical and horizontal position, integer, 0 <= G_v < H, 0 <= G_u < W.
- M: The number of obstacles, integer, 0 <= M <= H * W.
- Ov_i Ou_i: Obstacle vertical and horizontal position, integer, 0 <= Ov_i < H, 0 <= Ou_i < W.

### Example: in1.txt
<pre>
8
10 0 1
10 1 0
10 0 -1
10 -1 0
14 1 1
14 1 -1
14 -1 -1
14 -1 1 
10 10
0 0
9 9
1
4 4
</pre>

## Copyright
 * @author Keitaro Naruse
 * @date 2026-12-01, 2026-12-06
 * @copyright MIT License
