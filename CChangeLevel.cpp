// CChangeLevel.cpp: 實作檔案
//

#include "pch.h"
#include "Sokoban.h"
#include "afxdialogex.h"
#include "CChangeLevel.h"


// CChangeLevel 對話方塊

IMPLEMENT_DYNAMIC(CChangeLevel, CDialogEx)

CChangeLevel::CChangeLevel(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
	, input_level(0)
{

}

CChangeLevel::~CChangeLevel()
{
}

void CChangeLevel::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, input_level);
}


BEGIN_MESSAGE_MAP(CChangeLevel, CDialogEx)
END_MESSAGE_MAP()


// CChangeLevel 訊息處理常式
