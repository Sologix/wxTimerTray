#ifdef __WXMSW__
#include <wx/msw/msvcrt.h>      // redefines the new() operator 
#endif
#include <wx/wx.h>
#include "TimerTrayApp.h"
#include "MyTaskbarIcon.h"

IMPLEMENT_APP(TimerTrayApp)

bool TimerTrayApp::OnInit()
{
    m_pChecker = new wxSingleInstanceChecker();
    if ( m_pChecker->IsAnotherRunning() == true)
    {
        wxLogDebug("Another instance of TimerTray is already running");
        delete m_pChecker;
        m_pChecker = nullptr;
        return false;
    }

    wxInitAllImageHandlers();

    if ( !wxTaskBarIcon::IsAvailable() )
    {
        wxMessageBox
        (
            "There appears to be no system tray support in your current environment.",
            "Error",
            wxOK | wxICON_ERROR
        );

        return false;
    }

    m_pMainFrame = new TimerTrayMainFrame(nullptr);
    m_pMainFrame->Show(false);

	return true;
}

int TimerTrayApp::OnExit()
{
    delete m_pChecker;

	return 0;
}


