# 簡易地圖／路徑系統

## 程式功能
顯示地圖、用關鍵字搜尋地點、找路段最少的路徑、找任一條路徑、新增道路。
地圖為虛構範例，資料只存在記憶體中。

## 使用的資料結構與概念
- Graph（相鄰串列）：表示地點與道路
- Queue：BFS 走訪
- Stack：把 BFS 回溯出的路徑倒轉成正確順序
- DFS（遞迴）、Linear Search

## 編譯與執行
    gcc -std=c99 -Wall -Wextra main.c -o map
    ./map        (Windows: map.exe)
