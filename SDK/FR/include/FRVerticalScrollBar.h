#ifndef H_FRVerticalScrollBar
#define H_FRVerticalScrollBar

#include "FRObject.h"

class FRForm;

class FRVerticalScrollBar : public FRWidget
{
    Q_OBJECT
public:

    explicit FRVerticalScrollBar( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRVerticalScrollBar();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Vertical Scroll Bar" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


