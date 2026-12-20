#ifndef H_FRDial
#define H_FRDial

#include "FRWidget.h"

class FRDial : public FRWidget
{
    Q_OBJECT
public:

    explicit FRDial( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRDial();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Dial" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


