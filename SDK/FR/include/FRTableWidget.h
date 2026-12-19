#ifndef H_FRTableWidget
#define H_FRTableWidget

#include "FRObject.h"

class FRForm;

class FRTableWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTableWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTableWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Table Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


