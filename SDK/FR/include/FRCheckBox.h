#ifndef H_FRCheckBox
#define H_FRCheckBox

#include "FRObject.h"

class FRForm;

class FRCheckBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRCheckBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRCheckBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Check Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


