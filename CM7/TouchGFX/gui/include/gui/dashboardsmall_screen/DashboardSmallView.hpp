#ifndef DASHBOARDSMALLVIEW_HPP
#define DASHBOARDSMALLVIEW_HPP

#include <gui_generated/dashboardsmall_screen/DashboardSmallViewBase.hpp>
#include <gui/dashboardsmall_screen/DashboardSmallPresenter.hpp>

class DashboardSmallView : public DashboardSmallViewBase
{
public:
    DashboardSmallView();
    virtual ~DashboardSmallView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
    int tickCounter;

	void handleTickEvent();
	virtual void led2_control();
	virtual void led1_control();
	virtual void lock_unlock_fn();
};

#endif // DASHBOARDSMALLVIEW_HPP
