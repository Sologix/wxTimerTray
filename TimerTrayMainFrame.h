#ifndef __TIMERTRAYMAINFRAME__
#define __TIMERTRAYMAINFRAME__
#ifdef __WXMSW__
#include <wx/msw/msvcrt.h>      // redefines the new() operator 
#endif
#include <wx/wx.h>
#include <wx/timer.h>
#include <wx/notifmsg.h>
#include "TimerTrayUI.h"

class MyTaskBarIcon;

class TimerTrayMainFrame : public MainFrame
{
	public:
		TimerTrayMainFrame(wxWindow* parent);
		~TimerTrayMainFrame() override;
		void SaveLastTimerSetting() const;
		void OnClose( wxCloseEvent& event ) override;
		void CreateTaskBarIcon();

#if defined(__WXOSX__) && wxOSX_USE_COCOA
		MyTaskBarIcon* m_dockIcon;
#endif

	protected:
		wxTimer* m_pTimer;
		MyTaskBarIcon* m_pTaskBarIcon;
		long m_hours = 0;
		long m_minutes = 0;
		long m_seconds = 0;
		bool m_iconizeOnTimerTick = true;
		bool m_showIconInverted = false;

		void LoadLastTimerSetting() const;
		void FillComboBoxValues() const;
		void StartTimer();
		void StopTimer();
		void ToggleTimer();
		bool Countdown();
		void ShowElapsedDialog();
		void TimerElapsed();
		void ReloadTimer();
		void UpdateLabel() const;
		void UpdateNotificationToolTip() const;
		void OnTimer( wxTimerEvent& event );
		void OnStartResetBtnClicked(wxCommandEvent& event) override;
		void OnHoursSelected(wxCommandEvent& event) override;
		void OnMinutesSelected(wxCommandEvent& event) override;
		void OnSecondsSelected(wxCommandEvent& event) override;
};

#endif // __TIMERTRAYMAINFRAME__
