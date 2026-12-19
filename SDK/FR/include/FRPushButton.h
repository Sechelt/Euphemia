#ifndef H_FRPushButton
#define H_FRPushButton

#include "FRObject.h"

class FRForm;

class FRPushButton : public FRWidget
{
    Q_OBJECT
public:

    explicit FRPushButton( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRPushButton();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Push Button" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


