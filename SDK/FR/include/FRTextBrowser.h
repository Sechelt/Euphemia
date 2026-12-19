#ifndef H_FRTextBrowser
#define H_FRTextBrowser

#include "FRObject.h"

class FRForm;

class FRTextBrowser : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTextBrowser( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTextBrowser();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Text Browser" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


