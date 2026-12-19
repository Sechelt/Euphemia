#ifndef H_FRScrollArea
#define H_FRScrollArea

#include "FRObject.h"

class FRForm;

class FRScrollArea : public FRWidget
{
    Q_OBJECT
public:

    explicit FRScrollArea( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRScrollArea();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Scroll Area" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


