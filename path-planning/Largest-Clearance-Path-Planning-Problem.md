# The Largest-Clearance Path Planning Problem / 最大クリアランス経路計画問題
- Author: Keitaro Naruse
- Date: 2026-12-07
- License: MIT

## Definition of clearance / クリアランスの定義
- Point clearance: A distance to the nearest obstacle. / 
地点クリアランス: 各地点から最も近い障害物までの距離
- Path clearance: A minimum of point clearance along with a path. / 
経路クリアランス: 経路の中の最小の地点クリアランス

## Example / 例

### Workspace / 作業空間
- #: Obstacles / 障害物
- .: Free / 自由空間
<pre>
......#.
........
........
........
...#....
........
...#....
........
</pre>

### Point clearance / 地点クリアランス
We introduce the Manhattan distance for finding clearance of each point. / 
以下の例では各地点のクリアランスの計算にマンハッタン距離を導入した。
<pre>
65432101
65433212
54323323
43212334
32101234
43212345
32101234
43212345
</pre>

### Path  / 経路
<pre>
++....#.
.++++...
....++..
.....+++
...#...+
.......+
...#...+
.......+
</pre>

### Path clearance / 経路クリアランス
In a path shown by +, from a top left to a bottom right, a point clearance changes as follows. / 
左上から右下に移動する+で示される経路では地点クリアランスは以下のように変化する。
<pre>
++432101
6++++212
5432++23
43212+++
3210123+
4321234+
3210123+
4321234+
</pre>
<pre>
( 6 5 5 4 3 3 3 3 3 3 4 4 5 4 5 )
</pre>
A path clearance of the path is 3 because 3 is a minumum point clearance. / 
このパスの経路クリアランスは，地点クリアランスの最小値が3であるため3となる。

## Problem / 問題
Given, workspace, start and goal.  Find a path of maximum path clearance and output a path clearance and path length of it. If several paths of maximum clearance exist, find a path of the shortest length. You may output any of them if multiple paths of maximum-clearance and shortest-length. /

作業空間とスタート，ゴールが与えらえらる．
このときスタートからゴールまでの経路クリアランスを最大にする経路を求め，
その経路クリアランスと経路長を出力せよ．
もし経路クリアランスが最大の経路が複数存在するときは、経路長が短い経路を求めよ。
最大クリアランスで最小経路長の経路が複数存在するときは、どの経路を出力しても良い。

### Inputs /  入力
<pre>
H W 
S_11 S_12 ... S_1W
S_21 S_22 ... S_2W
...
S_H1 S_H2 ... S_HW
Sv Su
Gy Gu
</pre>

### Constraints / 制約