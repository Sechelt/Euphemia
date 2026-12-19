#ifndef H_FRHorizontalScrollBar
#define H_FRHorizontalScrollBar

#include "FRObject.h"

class FRForm;

class FRHorizontalScrollBar : public FRWidget
{
    Q_OBJECT
public:

    explicit FRHorizontalScrollBar( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRHorizontalScrollBar();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Horizontal Scroll Bar" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


