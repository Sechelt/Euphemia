#ifndef H_FRToolBox
#define H_FRToolBox

#include "FRObject.h"

class FRForm;

class FRToolBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRToolBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRToolBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Tool Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


