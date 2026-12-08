#include <gui/dashboardsmall_screen/DashboardSmallView.hpp>
#include "led_manger.h"
#include "esp32Com_manager.h"
#include "ON_OFF_controler.h"


DashboardSmallView::DashboardSmallView()
{

}

void DashboardSmallView::setupScreen()
{
    DashboardSmallViewBase::setupScreen();
}

void DashboardSmallView::tearDownScreen()
{
    DashboardSmallViewBase::tearDownScreen();
}






void DashboardSmallView::handleTickEvent(){

	tickCounter++;

	    // Insert each second tick
	    if (tickCounter % 5 == 0)
	    {
	    	Unicode::snprintf(powerTextBuffer, POWERTEXT_SIZE, "%d", get_battry_level_value());
	    	powerText.invalidate();

	    	Unicode::snprintf(speedTextBuffer, SPEEDTEXT_SIZE, "%d", get_speed_value());
	    	speedText.invalidate();
	    	Unicode::snprintf(timeTextBuffer1, TIMETEXTBUFFER1_SIZE, "%d", get_timedata_value());
	        timeText.invalidate();
	    	Unicode::snprintf(timeTextBuffer2, TIMETEXTBUFFER1_SIZE, "%d", get_timedata_value());
	        timeText.invalidate();
	    }
}



void DashboardSmallView::led2_control(){
	led2_toggle();
}


void DashboardSmallView::led1_control(){
	led1_toggle();
}

void DashboardSmallView::lock_unlock_fn(){
	ON_OFF_scotor();
}
