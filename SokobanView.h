
// SokobanView.h: CSokobanView 類別的介面
//

#pragma once
#include <sstream>
#include <fstream>
#include <vector>
#include <string>

class CSokobanView : public CView
{
protected: // 僅從序列化建立
	CSokobanView() noexcept;
	DECLARE_DYNCREATE(CSokobanView)

// 屬性
public:
	CSokobanDoc* GetDocument() const;

// 作業
public:

// 覆寫
public:
	virtual void OnDraw(CDC* pDC);  // 覆寫以描繪此檢視
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 程式碼實作
public:
	virtual ~CSokobanView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 產生的訊息對應函式
protected:
	DECLARE_MESSAGE_MAP()
public:
	int stage=0;
	char map_list[150][20] = { "map\\map000.txt","map\\map001.txt",
							   "map\\map002.txt","map\\map003.txt",
							   "map\\map004.txt","map\\map005.txt",
							   "map\\map006.txt","map\\map007.txt",
							   "map\\map008.txt","map\\map009.txt",
							   "map\\map010.txt","map\\map011.txt",
							   "map\\map012.txt","map\\map013.txt",
							   "map\\map014.txt","map\\map015.txt",
							   "map\\map016.txt","map\\map017.txt",
							   "map\\map018.txt","map\\map019.txt",
							   "map\\map020.txt","map\\map021.txt", 
							   "map\\map022.txt","map\\map023.txt",
							   "map\\map024.txt","map\\map025.txt",
							   "map\\map026.txt","map\\map027.txt",
							   "map\\map028.txt","map\\map029.txt",
							   "map\\map028.txt","map\\map031.txt",
							   "map\\map032.txt","map\\map033.txt",
							   "map\\map034.txt","map\\map035.txt",
							   "map\\map036.txt","map\\map037.txt",
							   "map\\map038.txt","map\\map039.txt",
							   "map\\map040.txt","map\\map041.txt",
							   "map\\map042.txt","map\\map043.txt", 
							   "map\\map044.txt","map\\map045.txt",
							   "map\\map046.txt","map\\map047.txt",
							   "map\\map048.txt","map\\map049.txt",
							   "map\\map050.txt"};
	std::string buffer;
	void Print_Map();
	int Pos_X;
	int Pos_Y;
	std::vector <int> int_map[50];
	void trans_map();
	int col;
	int NextToWorker(int);
	int Wplot_x;
	int Wplot_y;
	void MoveBox(int, int, int);
	void MoveWorker(int, int);
	bool special_condition;
	int NextNextToWorker(int);
	int counter;
	int Check_Arrival();
	void Read_Map();
	std::string map;
	int num;
	int boxes;
	int step = 0;
	bool begin;
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void ChangeLevel();
};

#ifndef _DEBUG  // 對 SokobanView.cpp 中的版本進行偵錯
inline CSokobanDoc* CSokobanView::GetDocument() const
   { return reinterpret_cast<CSokobanDoc*>(m_pDocument); }
#endif

