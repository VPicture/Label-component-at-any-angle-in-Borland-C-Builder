//---------------------------------------------------------------------------

#ifndef MyLabelH
#define MyLabelH
//---------------------------------------------------------------------------
#include <SysUtils.hpp>
#include <Controls.hpp>
#include <Graphics.hpp>
#include <Classes.hpp>
#include <Forms.hpp>
#include <StdCtrls.hpp>
#include <math.h>
#include <dstring.h>
//---------------------------------------------------------------------------
class PACKAGE TMyLabel : public TLabel
{
private:
   int FAngle;
   RECT Rect;        // Rect for label
   float rad;        // Angle in radians
   String Txt;       // Holder for Caption
   RECT GetRotatedRect(RECT, int, String);
   bool DrawRotated(RECT, String);
   bool IsTrueType(HFONT);
   void __fastcall SetAngle(int value);
//   void __fastcall Paint(void);
protected:     // Paint label
   virtual void __fastcall Paint(void);
public:        // Constructor
   __fastcall TMyLabel(TComponent* Owner);
__published:   // New property
   __property int Angle = {read=FAngle, write=SetAngle};
};
TMyLabel *MyLabel;
//---------------------------------------------------------------------------
#endif
