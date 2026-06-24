// CLoginDlg.cpp: 구현 파일
//

#include "pch.h"
#include "BookstoreAdmin.h"
#include "afxdialogex.h"
#include "CLoginDlg.h"
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

extern CDBManager g_db;

IMPLEMENT_DYNAMIC(CLoginDlg, CDialogEx)

CLoginDlg::CLoginDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LOGIN_DIALOG, pParent)
{
	GdiplusStartupInput gdiplusInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusInput, nullptr);
}

CLoginDlg::~CLoginDlg()
{
	GdiplusShutdown(m_gdiplusToken);
}

void CLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ID, m_editID);
	DDX_Control(pDX, IDC_EDIT_PW, m_editPW);
}

BEGIN_MESSAGE_MAP(CLoginDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CLoginDlg::OnBnClickedOk)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

BOOL CLoginDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	SetWindowText(L"관리자 로그인");

	// ── 전체화면 ──────────────────────────────────
	int sw = GetSystemMetrics(SM_CXSCREEN);
	int sh = GetSystemMetrics(SM_CYSCREEN);
	SetWindowPos(nullptr, 0, 0, sw, sh, SWP_NOZORDER);

	int cw = 460, ch = 700;
	int cx = (sw - cw) / 2, cy = (sh - ch) / 2;

	int ex = cx + 40, ew = cw - 80;
	m_editID.MoveWindow(ex, cy + 340, ew, 34);
	m_editPW.MoveWindow(ex, cy + 405, ew, 34);

	CWnd* pBtn = GetDlgItem(IDOK);
	if (pBtn) pBtn->MoveWindow(ex, cy + 460, ew, 42);

	m_fontEdit.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
	m_editID.SetFont(&m_fontEdit);
	m_editPW.SetFont(&m_fontEdit);
	if (pBtn) pBtn->SetFont(&m_fontEdit);

	m_brBg.CreateSolidBrush(RGB(235, 228, 210));
	m_brEdit.CreateSolidBrush(RGB(250, 247, 240));
	m_brBtn.CreateSolidBrush(RGB(160, 100, 40));

	return TRUE;
}

void CLoginDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	int sw = rcClient.Width(), sh = rcClient.Height();

	// ── 전체 배경 ─────────────────────────────────
	dc.FillSolidRect(&rcClient, RGB(235, 228, 210));

	// ── 배경 격자 패턴 ────────────────────────────
	CPen penGrid(PS_SOLID, 1, RGB(222, 215, 196));
	CPen* pOldPen = dc.SelectObject(&penGrid);
	for (int x = 0; x < sw; x += 40) { dc.MoveTo(x, 0); dc.LineTo(x, sh); }
	for (int y = 0; y < sh; y += 40) { dc.MoveTo(0, y); dc.LineTo(sw, y); }
	dc.SelectObject(pOldPen);

	// ── 카드 ──────────────────────────────────────
	int cw = 460, ch = 700;
	int cx = (sw - cw) / 2, cy = (sh - ch) / 2;

	// 그림자 (둥글게)
	CPen penShadow(PS_SOLID, 1, RGB(180, 165, 140));
	CBrush brShadow(RGB(180, 165, 140));
	CPen* pShadowOldPen = dc.SelectObject(&penShadow);
	CBrush* pShadowOldBr = dc.SelectObject(&brShadow);
	dc.RoundRect(cx + 6, cy + 8, cx + cw + 6, cy + ch + 8, 24, 24);
	dc.SelectObject(pShadowOldPen);
	dc.SelectObject(pShadowOldBr);
	brShadow.DeleteObject();
	penShadow.DeleteObject();

	// 카드 흰 배경 (모서리 둥글게)
	CPen penBorder(PS_SOLID, 1, RGB(200, 175, 130));
	CBrush brCard(RGB(255, 253, 248));
	CBrush* pNullBr = (CBrush*)dc.SelectObject(&brCard);
	pOldPen = dc.SelectObject(&penBorder);
	dc.RoundRect(cx, cy, cx + cw, cy + ch, 24, 24);
	dc.SelectObject(pOldPen);
	dc.SelectObject(pNullBr);
	brCard.DeleteObject();

	// ── 골드브라운 헤더 ───────────────────────────
	dc.FillSolidRect(cx, cy, cw, 235, RGB(160, 100, 40));
	dc.FillSolidRect(cx, cy + 232, cw, 4, RGB(200, 150, 70));

	// ── 로고 이미지 ───────────────────────────────
	{
		WCHAR exePath[MAX_PATH];
		GetModuleFileName(nullptr, exePath, MAX_PATH);
		CString logoPath(exePath);
		int slash = logoPath.ReverseFind(L'\\');
		if (slash >= 0) logoPath = logoPath.Left(slash + 1);
		logoPath += L"logo.png";

		Graphics graphics(dc.GetSafeHdc());
		Image* logo = Image::FromFile(logoPath);
		if (logo && logo->GetLastStatus() == Ok)
		{
			int lw = 108, lh = 108;
			int lx = cx + (cw - lw) / 2;
			int ly = cy + 20;
			// 흰 원형 배경
			SolidBrush brW(Color(255, 255, 255));
			graphics.FillEllipse(&brW, lx - 6, ly - 6, lw + 12, lh + 12);
			graphics.DrawImage(logo, lx, ly, lw, lh);
			delete logo;
		}
	}

	// ── 타이틀 ────────────────────────────────────
	dc.SetBkMode(TRANSPARENT);
	CFont fontTitle;
	fontTitle.CreateFont(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
	CFont* pOldFont = dc.SelectObject(&fontTitle);
	dc.SetTextColor(RGB(255, 250, 235));
	CRect rcTitle(cx, cy + 158, cx + cw, cy + 195);
	dc.DrawText(L"관리자 시스템", &rcTitle, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	// ── 서브타이틀 ────────────────────────────────
	CFont fontSub;
	fontSub.CreateFont(11, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
	dc.SelectObject(&fontSub);
	dc.SetTextColor(RGB(220, 190, 140));
	CRect rcSub(cx, cy + 200, cx + cw, cy + 216);
	dc.DrawText(L"KYUBOBOOK  ADMIN  SYSTEM", &rcSub, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	// ── 레이블 ────────────────────────────────────
	CFont fontLabel;
	fontLabel.CreateFont(12, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
	dc.SelectObject(&fontLabel);
	dc.SetTextColor(RGB(120, 80, 30));
	CRect rcLblID(cx + 40, cy + 323, cx + cw - 40, cy + 340);
	dc.DrawText(L"아이디", &rcLblID, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	CRect rcLblPW(cx + 40, cy + 388, cx + cw - 40, cy + 405);
	dc.DrawText(L"비밀번호", &rcLblPW, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

	// 입력란 언더라인
	dc.FillSolidRect(cx + 40, cy + 374, cw - 80, 2, RGB(200, 170, 110));
	dc.FillSolidRect(cx + 40, cy + 439, cw - 80, 2, RGB(200, 170, 110));

	// ── 카피라이트 ────────────────────────────────
	CFont fontCopy;
	fontCopy.CreateFont(10, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
	dc.SelectObject(&fontCopy);
	dc.SetTextColor(RGB(160, 140, 100));
	CRect rcCopy(cx, cy + 678, cx + cw, cy + 693);
	dc.DrawText(L"© 2026  KYUBOBOOK Admin System", &rcCopy, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	dc.SelectObject(pOldFont);
}

HBRUSH CLoginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	int id = pWnd->GetDlgCtrlID();

	if (nCtlColor == CTLCOLOR_EDIT)
	{
		pDC->SetBkColor(RGB(250, 247, 240));
		pDC->SetTextColor(RGB(80, 50, 20));
		return (HBRUSH)m_brEdit.GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_BTN && id == IDOK)
	{
		pDC->SetBkColor(RGB(160, 100, 40));
		pDC->SetTextColor(RGB(255, 255, 255));
		return (HBRUSH)m_brBtn.GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_DLG)
	{
		pDC->SetBkColor(RGB(235, 228, 210));
		return (HBRUSH)m_brBg.GetSafeHandle();
	}

	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CLoginDlg::OnBnClickedOk()
{
	CString id, pw;
	m_editID.GetWindowText(id);
	m_editPW.GetWindowText(pw);

	std::wstring query = L"SELECT COUNT(*) FROM Member WHERE MemberID='"
		+ std::wstring(id) + L"' AND Password='" + std::wstring(pw)
		+ L"' AND Role='admin'";

	if (g_db.ExecuteQuery(query) && g_db.Fetch()) {
		std::wstring cnt = g_db.GetData(1);
		if (cnt == L"1") {
			CDialogEx::OnOK();
			return;
		}
	}
	AfxMessageBox(L"ID 또는 비밀번호가 틀렸습니다.");
}