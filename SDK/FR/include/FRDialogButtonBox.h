#ifndef H_FRDialogButtonBox
#define H_FRDialogButtonBox

#include "FRObject.h"

class FRForm;

class FRDialogButtonBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRDialogButtonBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRDialogButtonBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Dialog Button Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


