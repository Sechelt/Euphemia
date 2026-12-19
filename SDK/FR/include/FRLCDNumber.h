#ifndef H_FRLCDNumber
#define H_FRLCDNumber

#include "FRObject.h"

class FRForm;

class FRLCDNumber : public FRWidget
{
    Q_OBJECT
public:

    explicit FRLCDNumber( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLCDNumber();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "LCD Number" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


