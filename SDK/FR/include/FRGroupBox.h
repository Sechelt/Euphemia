#ifndef H_FRGroupBox
#define H_FRGroupBox

#include "FRObject.h"

class FRForm;

class FRGroupBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRGroupBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRGroupBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Group Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


