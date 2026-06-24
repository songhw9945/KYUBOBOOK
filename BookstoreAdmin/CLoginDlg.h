#pragma once
#include "afxdialogex.h"
#include "CDBManager.h"
#include <gdiplus.h>

class CLoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLoginDlg)

public:
	CLoginDlg(CWnd* pParent = nullptr);
	virtual ~CLoginDlg();
	enum { IDD = IDD_LOGIN_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()

private:
	CEdit   m_editID;
	CEdit   m_editPW;
	CFont   m_fontEdit;
	CBrush  m_brBg;
	CBrush  m_brEdit;
	CBrush  m_brBtn;
	ULONG_PTR m_gdiplusToken;
};