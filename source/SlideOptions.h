#ifndef _SLIDE_OPTIONS_H
#define _SLIDE_OPTIONS_H

#include <View.h>
#include <Box.h>
#include <Slider.h>
#include <CheckBox.h>
#include <StringView.h>

#define SLIDE_CHANGE 'scha'
#define SLIDE_FORWARD 'sfor'
#define SLIDE_BACKWARD 'sbac'
#define SLIDE_RANDOM 'sran'

class SlideOptions: public BView {
  public:
   SlideOptions(BRect,char*);
   virtual void AttachedToWindow();
   void Flip(uint32);
   bigtime_t SliderValue();
   void SetSliderValue(bigtime_t);
   void Change();
  private:
   BCheckBox *forward,*backward,*random;
   BBox *slideBox;
   BStringView *display;
   BSlider *theSlider;
};

#endif