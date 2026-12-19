#ifndef H_FRTextEdit
#define H_FRTextEdit

#include "FRObject.h"

class FRForm;

class FRTextEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTextEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTextEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Text Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


