#ifndef H_FRStackedWidget
#define H_FRStackedWidget

#include "FRObject.h"

class FRForm;

class FRStackedWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRStackedWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRStackedWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Stacked Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


