#ifndef H_FRSpinBox
#define H_FRSpinBox

#include "FRObject.h"

class FRForm;

class FRSpinBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRSpinBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRSpinBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Spin Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


