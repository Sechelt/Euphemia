#ifndef H_FRTreeWidget
#define H_FRTreeWidget

#include "FRObject.h"

class FRForm;

class FRTreeWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTreeWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTreeWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Tree Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


