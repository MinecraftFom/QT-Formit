// Code written by Fom477
// Copyright Fom477 2026

#include <QImage>
#include <QPainter>

#include <gui.h>
#include <gui/util.h>

Formit::Gui::FormitGuiComponent::FormitGuiComponent(FormitInstance *Application) : ApplicationInstance(Application)
{
}

void Formit::Gui::FormitGuiComponent::PrintLog(const int Level, const QString &Message) const
{
    Log(this->ApplicationInstance->Logger, Level, Message.toUtf8());
}

Formit::Gui::Util::FormitAssetsComponent::FormitAssetsComponent(FormitInstance *Application, Assets *Asset, const int X, const int Y, const int Width, const int Height, QWidget *Parent) : FormitAssetsComponent(Application, Asset, QRectF(QPointF(X ,Y), QSizeF(Width, Height)), Parent)
{
}

Formit::Gui::Util::FormitAssetsComponent::FormitAssetsComponent(FormitInstance *Application, Assets *Asset, const QRect Rect, QWidget *Parent) : FormitAssetsComponent(Application, Asset, static_cast<QRectF>(Rect), Parent)
{
}

Formit::Gui::Util::FormitAssetsComponent::FormitAssetsComponent(FormitInstance *Application, Assets *Asset, const QRectF &Rect, QWidget *Parent) : QWidget(Parent), FormitGuiComponent(Application), Asset(Asset), Rect(Rect)
{
}

void Formit::Gui::Util::FormitAssetsComponent::paintEvent(QPaintEvent *event)
{
    switch (this->Asset->Type)
    {
        case COLOR:
        {
            QPainter Painter(this);
            const auto Color = static_cast<QString>(static_cast<char *>(this->Asset->Data));

            Painter.setBackground(QBrush(QColor(Color)));
        }
        case IMAGE:
        {
            QPainter Painter(this);
            const auto ImageData = static_cast<AssetsPiece *>(this->Asset->Data);

            const QImage Image(ImageData->Pixels, ImageData->W, ImageData->H, QImage::Format_RGB32);
            Painter.drawImage(this->Rect, Image);
        }
        default:
        {
            // G-U-N-M-U
        }
    }
}
