#ifndef H_FRToolButton
#define H_FRToolButton

#include "FRObject.h"

class FRForm;

class FRToolButton : public FRWidget
{
    Q_OBJECT
public:

    explicit FRToolButton( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRToolButton();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Tool Button" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


