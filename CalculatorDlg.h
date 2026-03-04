// CalculatorDlg.h : header file
//

#pragma once

#include "afxwin.h"

// CCalculatorDlg dialog
class CCalculatorDlg : public CDialogEx
{
// Construction
public:
	CCalculatorDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CALCULATOR_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnButtonNumber(UINT nID);
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonSubtract();
	afx_msg void OnButtonMultiply();
	afx_msg void OnButtonDivide();
	afx_msg void OnButtonEquals();
	afx_msg void OnButtonClear();
	afx_msg void OnButtonDecimal();
	afx_msg void OnButtonBackspace();

	DECLARE_MESSAGE_MAP()

// Calculator state
private:
	CString m_strDisplay;
	double m_fCurrentValue;
	double m_fPreviousValue;
	WCHAR m_chOperator;
	BOOL m_bNewNumber;
	BOOL m_bDecimalAdded;

	void UpdateDisplay();
	void PerformCalculation();
};
