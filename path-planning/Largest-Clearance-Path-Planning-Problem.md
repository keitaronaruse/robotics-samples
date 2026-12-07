# The Largest-Clearance Path Planning Problem / 最大クリアランス経路計画問題

## Definition of clearance of each point / 各地点のクリアランスの定義
- A distance to the nearest obstacle. 
- 各地点から最も近い障害物までの距離

### Example / 例
Workspace / 作業空間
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

Clearance of each point / 各地点のクリアランス
We introduce the Manhattan distance. / マンハッタン距離を導入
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
