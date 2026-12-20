#pragma once
// AirportView.h : header file
//

#include "defines.h"
#include "StdRaum.h"

#include <vector>

/////////////////////////////////////////////////////////////////////////////
// AirportView window

class AirportView : public CStdRaum {
    struct TakeoffAnimation {
        SLONG PlayerNum{};
        SLONG PlaneNum{};
        CString PlaneName;
        SLONG Startdate{};
        SLONG Startzeit{};
        SLONG TargetX{};
        ULONG TypeId{static_cast<ULONG>(-1)};
        CXPlane XPlane;
        XY Position;
        bool TaxiToRunway{false};
        bool Finished{false};
    };

    std::vector<TakeoffAnimation> TakeoffAnimations;

    // Construction
  public:
    AirportView(BOOL bHandy, ULONG PlayerNum);

    // Attributes:
  public:
    BOOL LButtonState{}; // Status des linken Mausknopfes
    ULONG EditObject;    // Das Objekt, was gerade am Cursor klebt
    ULONG EditObject2{}; // zweite Objekt (für Links)
    ULONG UnderCursor{}; // Das Objekt, über dem der Cursor gerade ist
    SLONG PersonsToAdd;  // Zahl Personen, die noch zum Test kommen sollen

    bool scrollLeftKey{false};
    bool scrollRightKey{false};

    // Operations
  public:
    void AnnouceTipDataUpdate(SLONG TipType);
    void ContinueTakeoffAnimation(SLONG PlayerNum, SLONG PlaneNum, const CString &PlaneName, SLONG Startdate, SLONG Startzeit, SLONG Ort,
                                  SLONG TargetX, XY Position);
    void StepTakeoffAnimations();
    void ReloadBitmaps(void);                  // Lädt alle Bitmaps erneut
    void FocusCameraOnPos(XY Pos, BOOL Speed); // Setzt die aktuelle Kameraposition
    void CenterCameraOnPlayer(void);
    void MoveCamera(void);

    // Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(AirportView)
    //}}AFX_VIRTUAL

    // Implementation
  public:
    virtual ~AirportView();

    // Generated message map functions
  protected:
    //{{AFX_MSG(AirportView)
    virtual void OnPaint();
    virtual void OnLButtonDown(UINT nFlags, CPoint point);
    virtual void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    virtual void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
    virtual void OnToggleEditor();
    virtual void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
    virtual void OnRButtonDown(UINT nFlags, CPoint point);
    virtual void OnSysChar(UINT nChar, UINT nRepCnt, UINT nFlags);
    virtual void OnLButtonDblClk(UINT nFlags, CPoint point);
    virtual void OnLButtonUp(UINT nFlags, CPoint point);
    //}}AFX_MSG
    // DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
