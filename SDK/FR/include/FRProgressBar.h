#ifndef H_FRProgressBar
#define H_FRProgressBar

#include "FRObject.h"

class FRForm;

class FRProgressBar : public FRWidget
{
    Q_OBJECT
public:

    explicit FRProgressBar( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRProgressBar();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Progress Bar" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


