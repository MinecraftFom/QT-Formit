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

void Formit::Gui::Util::FormitAssetsComponent::paintEvent(QPaintEvent *Event)
{
    Q_UNUSED(Event);

    switch (this->Asset->Type)
    {
        case COLOR:
        {
            QPainter Painter(this);
            const auto ColorData = static_cast<const AssetsColor *>(this->Asset->Data);

            switch (ColorData->Type)
            {
                case 0:
                    Painter.setBackground(QBrush(QColor(ColorData->Colors[0])));
                case 1:
                {
                    QLinearGradient Gradient(0, 0, this->width(), this->height());
                    const size_t ColorCount = ColorData->ColorCount;
                    const double Distance = 1.0 / static_cast<double>(ColorCount - 1);
                    for (int I = 0; I < ColorCount; I++)
                    {
                        const double Position = I == ColorCount - 1? 1.0: I * Distance; // To prevent deviation caused by double numbers
                        Gradient.setColorAt(Position, ColorData->Colors[I]);
                    }

                    Painter.fillRect(this->Rect, Gradient);
                }
                default:
                    this->PrintLog(ERROR, "Invalid color type");
            }
        }
        case IMAGE:
        {
            QPainter Painter(this);
            const auto ImageData = static_cast<AssetsImage *>(this->Asset->Data);

            const QImage Image(ImageData->Pixels, ImageData->Width, ImageData->Height, QImage::Format_RGB32);
            Painter.drawImage(this->Rect, Image);
        }
        default:
        {
            // G-U-N-M-U
        }
    }
}
