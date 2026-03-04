// CalculatorDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "Calculator.h"
#include "CalculatorDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCalculatorDlg dialog

CCalculatorDlg::CCalculatorDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CALCULATOR_DIALOG, pParent)
	, m_strDisplay(_T("0"))
	, m_fCurrentValue(0.0)
	, m_fPreviousValue(0.0)
	, m_chOperator(L'\0')
	, m_bNewNumber(TRUE)
	, m_bDecimalAdded(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCalculatorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DISPLAY, m_displayStatic); // We'll use a static control for display
}

BEGIN_MESSAGE_MAP(CCalculatorDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_COMMAND_RANGE(IDC_BUTTON_0, IDC_BUTTON_9, OnButtonNumber)
	ON_BN_CLICKED(IDC_BUTTON_ADD, &CCalculatorDlg::OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_SUBTRACT, &CCalculatorDlg::OnButtonSubtract)
	ON_BN_CLICKED(IDC_BUTTON_MULTIPLY, &CCalculatorDlg::OnButtonMultiply)
	ON_BN_CLICKED(IDC_BUTTON_DIVIDE, &CCalculatorDlg::OnButtonDivide)
	ON_BN_CLICKED(IDC_BUTTON_EQUALS, &CCalculatorDlg::OnButtonEquals)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CCalculatorDlg::OnButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_DECIMAL, &CCalculatorDlg::OnButtonDecimal)
	ON_BN_CLICKED(IDC_BUTTON_BACKSPACE, &CCalculatorDlg::OnButtonBackspace)
END_MESSAGE_MAP()

// CCalculatorDlg message handlers

BOOL CCalculatorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	// Get handle to display control and set font
	m_displayStatic.SubclassDlgItem(IDC_DISPLAY, this);
	m_displayStatic.SetFont(GetFont());

	UpdateDisplay();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CCalculatorDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CCalculatorDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCalculatorDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CCalculatorDlg::OnButtonNumber(UINT nID)
{
	int nNumber = nID - IDC_BUTTON_0;

	if (m_bNewNumber)
	{
		m_strDisplay.Format(L"%d", nNumber);
		m_bNewNumber = FALSE;
	}
	else
	{
		if (m_strDisplay == L"0")
			m_strDisplay.Format(L"%d", nNumber);
		else
			m_strDisplay.AppendFormat(L"%d", nNumber);
	}

	m_bDecimalAdded = FALSE;
	UpdateDisplay();
}

void CCalculatorDlg::OnButtonAdd()
{
	if (!m_bNewNumber)
	{
		PerformCalculation();
		m_bNewNumber = TRUE;
	}
	m_fPreviousValue = _wtof(m_strDisplay);
	m_chOperator = L'+';
}

void CCalculatorDlg::OnButtonSubtract()
{
	if (!m_bNewNumber)
	{
		PerformCalculation();
		m_bNewNumber = TRUE;
	}
	m_fPreviousValue = _wtof(m_strDisplay);
	m_chOperator = L'-';
}

void CCalculatorDlg::OnButtonMultiply()
{
	if (!m_bNewNumber)
	{
		PerformCalculation();
		m_bNewNumber = TRUE;
	}
	m_fPreviousValue = _wtof(m_strDisplay);
	m_chOperator = L'*';
}

void CCalculatorDlg::OnButtonDivide()
{
	if (!m_bNewNumber)
	{
		PerformCalculation();
		m_bNewNumber = TRUE;
	}
	m_fPreviousValue = _wtof(m_strDisplay);
	m_chOperator = L'/';
}

void CCalculatorDlg::OnButtonEquals()
{
	PerformCalculation();
	m_chOperator = L'\0';
	m_bNewNumber = TRUE;
}

void CCalculatorDlg::OnButtonClear()
{
	m_strDisplay = L"0";
	m_fCurrentValue = 0.0;
	m_fPreviousValue = 0.0;
	m_chOperator = L'\0';
	m_bNewNumber = TRUE;
	m_bDecimalAdded = FALSE;
	UpdateDisplay();
}

void CCalculatorDlg::OnButtonDecimal()
{
	if (!m_bDecimalAdded)
	{
		if (m_bNewNumber)
		{
			m_strDisplay = L"0.";
			m_bNewNumber = FALSE;
		}
		else
		{
			m_strDisplay.Append(L".");
		}
		m_bDecimalAdded = TRUE;
		UpdateDisplay();
	}
}

void CCalculatorDlg::OnButtonBackspace()
{
	if (m_strDisplay.GetLength() > 1)
	{
		m_strDisplay = m_strDisplay.Left(m_strDisplay.GetLength() - 1);
	}
	else
	{
		m_strDisplay = L"0";
	}
	UpdateDisplay();
}

void CCalculatorDlg::UpdateDisplay()
{
	// Update the static text control
	SetDlgItemText(IDC_DISPLAY, m_strDisplay);
}

void CCalculatorDlg::PerformCalculation()
{
	m_fCurrentValue = _wtof(m_strDisplay);

	switch (m_chOperator)
	{
	case L'+':
		m_fCurrentValue = m_fPreviousValue + m_fCurrentValue;
		break;
	case L'-':
		m_fCurrentValue = m_fPreviousValue - m_fCurrentValue;
		break;
	case L'*':
		m_fCurrentValue = m_fPreviousValue * m_fCurrentValue;
		break;
	case L'/':
		if (m_fCurrentValue != 0.0)
			m_fCurrentValue = m_fPreviousValue / m_fCurrentValue;
		else
		{
			MessageBox(L"Error: Division by zero!", L"Calculator", MB_ICONERROR | MB_OK);
			m_strDisplay = L"0";
			UpdateDisplay();
			return;
		}
		break;
	default:
		return;
	}

	// Convert result to string
	if (m_fCurrentValue == floor(m_fCurrentValue))
		m_strDisplay.Format(L"%.0f", m_fCurrentValue);
	else
		m_strDisplay.Format(L"%.6f", m_fCurrentValue);

	// Remove trailing zeros
	m_strDisplay.TrimRight(L'0');
	if (m_strDisplay.Right(1) == L".")
		m_strDisplay.Append(L"0");

	UpdateDisplay();
}
