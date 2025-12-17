
// SokobanView.cpp: CSokobanView 類別的實作
//

#include "pch.h"
#include "framework.h"
#include <locale.h>
#include <string.h>
#include <fstream>
#include <cstring>
#include <stdio.h>
// SHARED_HANDLERS 可以定義在實作預覽、縮圖和搜尋篩選條件處理常式的
// ATL 專案中，並允許與該專案共用文件程式碼。
#ifndef SHARED_HANDLERS
#include "Sokoban.h"
#endif

#include "SokobanDoc.h"
#include "SokobanView.h"
#include "CChangeLevel.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSokobanView

IMPLEMENT_DYNCREATE(CSokobanView, CView)

BEGIN_MESSAGE_MAP(CSokobanView, CView)
	// 標準列印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_32771, &CSokobanView::ChangeLevel)
END_MESSAGE_MAP()

// CSokobanView 建構/解構

CSokobanView::CSokobanView() noexcept
{
	// TODO: 在此加入建構程式碼
	begin = true;
	num = 0;
	Pos_X = 0;
	Pos_Y = 0;
	col = 0;
	boxes = 0;
	counter = 0;

}

CSokobanView::~CSokobanView()
{
}

BOOL CSokobanView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此經由修改 CREATESTRUCT cs 
	// 達到修改視窗類別或樣式的目的

	return CView::PreCreateWindow(cs);
}

// CSokobanView 繪圖

void CSokobanView::OnDraw(CDC* pDC)
{
	CSokobanDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 在此加入原生資料的描繪程式碼
	if (begin)
	{
		Read_Map();
		trans_map();
		Print_Map();
		begin = false;
	}

}


// CSokobanView 列印

BOOL CSokobanView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 預設的準備列印程式碼
	return DoPreparePrinting(pInfo);
}

void CSokobanView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 加入列印前額外的初始設定
}

void CSokobanView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 加入列印後的清除程式碼
}


// CSokobanView 診斷

#ifdef _DEBUG
void CSokobanView::AssertValid() const
{
	CView::AssertValid();
}

void CSokobanView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CSokobanDoc* CSokobanView::GetDocument() const // 內嵌非偵錯版本
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSokobanDoc)));
	return (CSokobanDoc*)m_pDocument;
}
#endif //_DEBUG


// CSokobanView 訊息處理常式


void CSokobanView::trans_map()
{
	int k = 300;
	int l = 0;
	boxes = 0;
	for (int i = 0; i < buffer.size(); i++)
	{
		if (buffer[i] != '\n')
		{
			if (buffer[i] == 'H')
				int_map[col].push_back(1);
			else if (buffer[i] == 'W')
				int_map[col].push_back(2);
			else if (buffer[i] == 'B')
				int_map[col].push_back(4);
			else if (buffer[i] == 'D')
				int_map[col].push_back(8);
			else if (buffer[i] == 'C')
				int_map[col].push_back(9);
			else if (buffer[i] == ' ')
				int_map[col].push_back(0);
		}
		else
			col += 1;
	}

	for (int i = 0; i < col; i++)
		for (int j = 0; j < int_map[i].size(); j++)
			if (int_map[i].at(j) == 4 || int_map[i].at(j) == 9)
				boxes += 1;
}



void CSokobanView::Print_Map()
{
	CClientDC aDC(this);
	CDC memdc;
	CString test;

	CBitmap well;
	CBitmap worker;
	CBitmap destination;
	CBitmap box;
	CBitmap space;
	CBitmap Rbox;
	CBitmap empty;

	well.LoadBitmap(IDB_BITMAP2);
	worker.LoadBitmap(IDB_BITMAP3);
	destination.LoadBitmap(IDB_BITMAP4);
	box.LoadBitmap(IDB_BITMAP5);
	space.LoadBitmap(IDB_BITMAP6);
	Rbox.LoadBitmap(IDB_BITMAP7);
	empty.LoadBitmap(IDB_BITMAP1);

	memdc.CreateCompatibleDC(&aDC);
	CString level;
	level.Format(L"Level:%d", stage);
	aDC.TextOutW(500, 50, level);
	

	for (int i = 0; i < col; i++)
	{
		for (int j = 0; j < int_map[i].size(); j++)
		{
			if (int_map[i].at(j) == 0)
			{
				memdc.SelectObject(&space);
				aDC.BitBlt(Pos_X, Pos_Y, 96, 96, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			else if (int_map[i].at(j) == 1)
			{
				memdc.SelectObject(&well);
				aDC.BitBlt(Pos_X, Pos_Y, 96, 96, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			else if (int_map[i].at(j) == 2)
			{
				memdc.SelectObject(&worker);
				aDC.BitBlt(Pos_X, Pos_Y, 96, 96, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			else if (int_map[i].at(j) == 4)
			{
				memdc.SelectObject(&box);
				aDC.BitBlt(Pos_X, Pos_Y, 96, 96, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			else if (int_map[i].at(j) == 8)
			{
				memdc.SelectObject(&destination);
				aDC.BitBlt(Pos_X, Pos_Y, 96, 96, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			else if (int_map[i].at(j) == 9)
			{
				memdc.SelectObject(&Rbox);
				aDC.BitBlt(Pos_X, Pos_Y, 48, 48, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			if (j == int_map[i].size() - 1)
			{
				Pos_Y += 30;
				Pos_X = 0;
			}
		}
	}
	Pos_X = 0;
	Pos_Y = 0;
	CString stp;
	stp.Format(L"Steps:%d    ", step);
	aDC.TextOutW(500, 200, stp);
	if (Check_Arrival() == boxes)		//換下一張圖
	{
		step = 0;
		stage += 1;
		AfxMessageBox(L"Psss!\nPress SPACE to the  next level.");
		boxes = 0;
		for (int i = 0; i < col; i++)
		{
			for (int j = 0; j < int_map[i].size(); j++)
			{
				memdc.SelectObject(&empty);
				aDC.BitBlt(Pos_X, Pos_Y, 48, 48, &memdc, 0, 0, SRCCOPY);
				Pos_X += 30;
			}
			Pos_X = 0;
			Pos_Y += 30;
		}
		Pos_X = 0;
		Pos_Y = 0;

		for (int i = 0; i < col; i++)//清空
			int_map[i].clear();
		col = 0;

		
		Read_Map();
		trans_map();
		Print_Map();
	}
}







int CSokobanView::NextToWorker(int next)
{
	// TODO: 請在此新增您的實作程式碼.
	CClientDC aDC(this);
	for (int i = 0; i < col; i++)
		for (int j = 0; j < int_map[i].size(); j++)
		{
			if (int_map[i].at(j) == 2)
			{
				Wplot_y = i;
				Wplot_x = j;
				break;
			}
		}
	CString test;
	//test.Format(L"Wplot_y=%d,Wplot_x=%d", Wplot_y, Wplot_x);
	//aDC.TextOutW(500, 500, test);
	if (next == 0)
		return int_map[Wplot_y].at(Wplot_x - 1);
	else if (next == 1)
		return int_map[Wplot_y + 1].at(Wplot_x);
	else if (next == 2)
		return int_map[Wplot_y - 1].at(Wplot_x);
	else if (next == 3)
		return int_map[Wplot_y].at(Wplot_x + 1);

}

void CSokobanView::MoveWorker(int d, int next)
{
	// TODO: 請在此新增您的實作程式碼.
	if (next == 0)
	{
		if (d == 0)
		{
			int_map[Wplot_y].at(Wplot_x - 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = FALSE;
		}
		else if (d == 1)
		{
			int_map[Wplot_y + 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = FALSE;
		}
		else if (d == 2)
		{
			int_map[Wplot_y - 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = FALSE;
		}
		else if (d == 3)
		{
			int_map[Wplot_y].at(Wplot_x + 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = FALSE;
		}
	}
	else
	{
		if (d == 0)
		{
			int_map[Wplot_y].at(Wplot_x - 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = TRUE;
		}
		else if (d == 1)
		{
			int_map[Wplot_y + 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = TRUE;
		}
		else if (d == 2)
		{
			int_map[Wplot_y - 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = TRUE;
		}
		else if (d == 3)
		{
			int_map[Wplot_y].at(Wplot_x + 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			special_condition = TRUE;
		}
	}
	step++;
}

void CSokobanView::MoveBox(int d, int next, int nextnext)
{
	// TODO: 請在此新增您的實作程式碼.

	if (nextnext == 0)
	{
		if (d == 0)
		{
			int_map[Wplot_y].at(Wplot_x - 2) = 4;
			int_map[Wplot_y].at(Wplot_x - 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
			else
				special_condition = FALSE;
		}
		else if (d == 1)
		{
			int_map[Wplot_y + 2].at(Wplot_x) = 4;
			int_map[Wplot_y + 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
			else
				special_condition = FALSE;
		}
		else if (d == 2)
		{
			int_map[Wplot_y - 2].at(Wplot_x) = 4;
			int_map[Wplot_y - 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
			else
				special_condition = FALSE;
		}
		else if (d == 3)
		{
			int_map[Wplot_y].at(Wplot_x + 2) = 4;
			int_map[Wplot_y].at(Wplot_x + 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
			else
				special_condition = FALSE;
		}
	}
	else if (nextnext == 8)
	{
		if (d == 0)
		{
			int_map[Wplot_y].at(Wplot_x - 2) = 9;
			int_map[Wplot_y].at(Wplot_x - 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
		}
		if (d == 1)
		{
			int_map[Wplot_y + 2].at(Wplot_x) = 9;
			int_map[Wplot_y + 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
		}
		if (d == 2)
		{
			int_map[Wplot_y - 2].at(Wplot_x) = 9;
			int_map[Wplot_y - 1].at(Wplot_x) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
		}
		if (d == 3)
		{
			int_map[Wplot_y].at(Wplot_x + 2) = 9;
			int_map[Wplot_y].at(Wplot_x + 1) = 2;
			int_map[Wplot_y].at(Wplot_x) = 0;
			if (special_condition == TRUE)
				int_map[Wplot_y][Wplot_x] = 8;
			if (next == 9)
				special_condition = TRUE;
		}
	}
}



int CSokobanView::NextNextToWorker(int d)
{
	// TODO: 請在此新增您的實作程式碼.

	if (d == 0)
		return int_map[Wplot_y].at(Wplot_x - 2);
	else if (d == 1)
		return int_map[Wplot_y + 2].at(Wplot_x);
	else if (d == 2)
		return int_map[Wplot_y - 2].at(Wplot_x);
	else if (d == 3)
		return int_map[Wplot_y].at(Wplot_x + 2);
}


int CSokobanView::Check_Arrival()
{
	// TODO: 請在此新增您的實作程式碼.
	int arrival = 0;
	for (int i = 0; i < col; i++)
		for (int j = 0; j < int_map[i].size(); j++)
			if (int_map[i].at(j) == 9)
				arrival += 1;
	CClientDC aDC(this);
	CString test;
	test.Format(L"Destination=%d", boxes);
	aDC.TextOutW(500, 100, test);
	test.Format(L"Arrival=%d", arrival);
	aDC.TextOutW(500, 150, test);
	return arrival;
}


void CSokobanView::Read_Map()
{
	std::ifstream ifs(map_list[stage]);

	std::stringstream ss;
	ss << ifs.rdbuf();
	buffer = ss.str();
	ss.str("");
	//有讀到了，別亂動

}

void CSokobanView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	int d;
	int next;
	int nextnext;
	counter += 1;

	if (nChar == VK_LEFT)
		d = 0;
	else if (nChar == VK_DOWN)
		d = 1;
	else if (nChar == VK_UP)
		d = 2;
	else if (nChar == VK_RIGHT)
		d = 3;

	next = NextToWorker(d);
	if (next == 0 || next == 8)
		MoveWorker(d, next);
	else if (next == 4 || next == 9)
	{
		nextnext = NextNextToWorker(d);
		MoveBox(d, next, nextnext);
	}


	Print_Map();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CSokobanView::ChangeLevel()
{
	CClientDC aDC(this);
	CDC memdc;
	CBitmap empty;
	empty.LoadBitmap(IDB_BITMAP1);

	memdc.CreateCompatibleDC(&aDC);
	memdc.SelectObject(&empty);
	//aDC.UpdateAllViews(NULL);
	// TODO: 在此加入您的命令處理常式程式碼
	CChangeLevel DialogWindow;
	if (DialogWindow.DoModal() == IDOK) stage = DialogWindow.input_level;
	CRect rect;
	GetClientRect(&rect);
	aDC.FillSolidRect(&rect, RGB(255, 255, 255));
	for (int i = 0; i < col; i++)
	{
		for (int j = 0; j < int_map[i].size(); j++)
		{
			memdc.SelectObject(&empty);
			aDC.BitBlt(Pos_X, Pos_Y, 48, 48, &memdc, 0, 0, SRCCOPY);
			Pos_X += 30;
		}
		Pos_X = 0;
		Pos_Y += 30;
	}
	Pos_X = 0;
	Pos_Y = 0;
	step = 0;
	for (int i = 0; i < col; i++)//清空
		int_map[i].clear();
	col = 0;
	Read_Map();
	trans_map();
	Print_Map();
}
