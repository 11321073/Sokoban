#pragma once
#include "afxdialogex.h"


// CChangeLevel 對話方塊

class CChangeLevel : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeLevel)

public:
	CChangeLevel(CWnd* pParent = nullptr);   // 標準建構函式
	virtual ~CChangeLevel();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	int input_level;
};
