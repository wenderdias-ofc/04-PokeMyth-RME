//////////////////////////////////////////////////////////////////////
// This file is part of Remere's Map Editor
//////////////////////////////////////////////////////////////////////

#ifndef RME_ABOUT_WINDOW_H_
#define RME_ABOUT_WINDOW_H_

#include "main.h"

class AboutWindow : public wxDialog {
public:
	AboutWindow(wxWindow* parent);
	~AboutWindow();

	void OnClickOK(wxCommandEvent &);

private:
	wxSizer* topsizer;

	DECLARE_EVENT_TABLE()
};

#endif
