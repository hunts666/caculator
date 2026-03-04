// Calculator.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Calculator.h"
#include "CalculatorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCalculatorApp

BEGIN_MESSAGE_MAP(CCalculatorApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, &CCalculatorApp::OnAppAbout)
END_MESSAGE_MAP()

CCalculatorApp::CCalculatorApp()
{
	// TODO: replace application ID string below with unique ID string; recommended
	// format for string is: CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("Calculator.AppID.NoVersion"));
}

CCalculatorApp theApp;

BOOL CCalculatorApp::InitInstance()
{
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// Create the shell manager, in order to get rich tooltips
	CShellManager *pShellManager = new CShellManager;

	// Standard initialization
	SetRegistryKey(_T("Hunts666"));

	CCalculatorDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE to exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

void CCalculatorApp::OnAppAbout()
{
	CDialog dlgAbout(IDD_ABOUTBOX);
	dlgAbout.DoModal();
}

int CCalculatorApp::ExitInstance()
{
	Gdiplus::GdiplusShutdown(gdiplusToken);
	return CWinApp::ExitInstance();
}
