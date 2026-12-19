#ifndef H_FRTabWidget
#define H_FRTabWidget

#include "FRObject.h"

class FRForm;

class FRTabWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTabWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTabWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Tab Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


