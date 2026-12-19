#ifndef H_FRListWidget
#define H_FRListWidget

#include "FRObject.h"

class FRForm;

class FRListWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRListWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRListWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "List Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


