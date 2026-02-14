### 文字列内の最長回文文字列を求める

Manacherのアルゴリズムを使わず最長回文半径を求める
```C++
 string str;
 cin >> str;
 int len = str.length();
 int p[len];

 // i番目を中心とする最長回文半径を求める
 for (int i = 0; i < len; i++) {
    // "aaabbbaaa"
    // "121151121"
    while (0 <= i-p[i] && i+p[i] < len     // 元の場所+-半径が範囲内
            && str[i+p[i]] == str[i-p[i]]) // 回文である
    {
        p[i]++;
    }
 }
```
- 回文は前後を反転させても同じになる
- 最長回文半径そのものも対称性を持つ

#### Manacherのアルゴリズム
##### アイデア
既に計算したものを利用して調べるまでもなく、回文になるとわかっている部分の計算を行う
##### 奇数長の部分回文$d_{odd}[]$を求める方法
- 各最長回文半径を求める際に最後に発見した回文のインデックス$l,r$を保持しておく
例えば最初の文字について探索したあとは$(l,r)=(0,1)$

${i-1}$以下の$d_{odd}[]$が計算済みの場合の$d_{odd}[i]$の計算
- $r<=i$の場合(現在のインデックスが部分回文の外である場合)
$d_{odd}[i]$をインクリメントし、$[i-d_{odd}[i] ... i+d_{odd}[i]]$の文字列が回文であるか確かめる
もし元の文字列sの境界を超える、または回文で無くなった時点で止める
→この時点で$d_{odd}[i]$が求まる
→求まった時点で$(l,r)$を更新する
- $i<=r$の場合
部分回文$(l,r)$の中心を見つける　例: $j=l+(r-i)$について$d_{odd}[j]$の値を参照する
→$j$は$i$と$(l+r)/2$のような対照的な位置関係にあると言える
→ほとんどの場合下の図のように$d_{odd}[i]=d_{odd}[j]$と言える
```Math
\ldots\ 
\overbrace{
    s_{l+1}\ \ldots\ 
    \underbrace{
        s_{j-d_{odd}[j]+1}\ \ldots\ s_j\ \ldots\ s_{j+d_{odd}[j]-1}\ 
    }_\text{palindrome}\ 
    \ldots\ 
    \underbrace{
        s_{i-d_{odd}[j]+1}\ \ldots\ s_i\ \ldots\ s_{i+d_{odd}[j]-1}\ 
    }_\text{palindrome}\ 
    \ldots\ s_{r-1}\ 
}^\text{palindrome}\ 
\ldots
```
しかし以下のようなケースでは正しく対処できない
- 内側の部分回文が外側の部分回文の境界に達している場合
 例えば$j-d_{odd}[j]<=l$のとき、iの位置の回文が正しいと断言できない
→回文の長さは$d_{odd}[i]=r-i$のように制限する必要がある
```Math
\ldots\ 
\overbrace{
    \underbrace{
        s_{l+1}\ \ldots\ s_j\ \ldots\ s_{j+(j-l)-1}\ 
    }_\text{palindrome}\ 
    \ldots\ 
    \underbrace{
        s_{i-(r-i)+1}\ \ldots\ s_i\ \ldots\ s_{r-1}
    }_\text{palindrome}\ 
}^\text{palindrome}\ 
\underbrace{
    \ldots \ldots \ldots \ldots \ldots
}_\text{try moving here}
```
実装
```C++
vector<int> manacher_odd(string s) {
    int n = s.size();
    s = "$" + s + "^";
    vector<int> d(n+2);
    int l = 0, r = 1;
    for (int i = 1; i <= n; i++) {
        d[i] = min(r-i, d[l + (r-i)]);
        while (s[i - d[i]] == s[i + d[i]]) {
            d[i]++;
        }
        if(i + d[i] > r) {
            l = i-d[i], r = i+d[i];
        }
    }
    return vector<int>(begin(d) + 1, end(d) - 1);
}
```