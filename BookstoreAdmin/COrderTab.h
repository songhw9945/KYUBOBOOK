#pragma once
#include "afxdialogex.h"
#include "CDBManager.h"

class COrderTab : public CDialogEx
{
    DECLARE_DYNAMIC(COrderTab)

public:
    COrderTab(CWnd* pParent = nullptr);
    virtual ~COrderTab();

    enum { IDD = IDD_ORDER_TAB };

    void SearchOrders(const CString& keyword);  // CAdminMainDlg에서 호출
    void ReloadOrders();                        // 외부/타이머에서 현재 필터 기준 새로고침

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK() {}
    virtual void OnCancel() {}

    afx_msg void OnBnClickedRadioAll();
    afx_msg void OnBnClickedRadioWaiting();
    afx_msg void OnBnClickedRadioShipping();
    afx_msg void OnBnClickedRadioDone();
    afx_msg void OnBnClickedOrderDetail();
    afx_msg void OnBnClickedStatus();
    afx_msg void OnBnClickedNotify();
    afx_msg void OnBnClickedDispatchApprove();
    afx_msg void OnBnClickedForceDone();
    afx_msg void OnBnClickedOrderCancel();
    afx_msg void OnItemChangedOrderList(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnDestroy();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnCustomDrawList(NMHDR* pNMHDR, LRESULT* pResult);

    DECLARE_MESSAGE_MAP()

private:
    CListCtrl m_listOrder;
    HBRUSH    m_hBrushBg;
    HFONT     m_hFont;
    CString   m_currentFilter;

    void LoadOrders(const std::wstring& filter = L"");
    void SetupListColumns();
    void ApplyListStyle();
    std::wstring MakeOrderQuery(const std::wstring& whereClause) const;
    CString EscapeSqlCString(const CString& value) const;

    CString GetSelectedOrderID() const;
    CString GetSelectedOrderStatus() const;
    CString GetSelectedHardwareStatus() const;
    bool IsSelectedOrderCanceled(bool showMessage = true) const;

    void RefreshDispatchPanel();
    void AppendDispatchLog(const CString& text);
    void MoveDlgItem(int id, int x, int y, int w, int h);
    void LayoutControls(int cx, int cy);
};
