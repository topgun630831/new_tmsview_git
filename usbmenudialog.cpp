#include <QPainter>
#include <QDebug>
#include <QPixmap>
#include <QDesktopWidget>
#include <QFile>
#include <QDir>

#include "usbmenudialog.h"
#include "ui_usbmenudialog.h"
#include "infomationdialog.h"

UsbMenuDialog::UsbMenuDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UsbMenuDialog)
{
    ui->setupUi(this);

    bUnstoring = false;
    bSetup = false;

    const QRect screen = QApplication::desktop()->screenGeometry();
    this->move( screen.center() - this->rect().center() );

    QString sourcePath = "/app/wwwroot/tmp/usbdisk/logo.png";

    if (QFile::exists(sourcePath) != true)
    {
        ui->Logo_copy->setVisible(false);
        ui->Logo_remove->setVisible(false);
    }
}

UsbMenuDialog::~UsbMenuDialog()
{
    delete ui;
}

void UsbMenuDialog::paintEvent(QPaintEvent *)
{
    QPainter	p(this);
    QPen pen;
    pen.setWidth(3);
    pen.setColor(Qt::white);

    QSize size = frameSize();
    p.setPen(pen);
    p.drawLine(0, 0, size.rwidth(), 0);
    p.drawLine(0, 0, 0, size.rheight());
    pen.setColor(Qt::darkGray);
    p.setPen(pen);
    p.drawLine(size.rwidth(), 0, size.rwidth(), size.rheight());
    p.drawLine(0, size.rheight(), size.rwidth(), size.rheight());
}


void UsbMenuDialog::on_Unstoring_clicked()
{
    bUnstoring = true;
    bSetup = false;
    QDialog::accept();
}

void UsbMenuDialog::on_Setup_clicked()
{
    bUnstoring = false;
    bSetup = true;
    QDialog::accept();
}

void UsbMenuDialog::on_Logo_copy_clicked()
{
    QString path = "/data/.logo";
    QDir dir(path);

    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QString sourcePath = "/app/wwwroot/tmp/usbdisk/logo.png";
    QString destPath = "/data/.logo/logo.png";

    if (QFile::exists(destPath)) {
        QFile::remove(destPath);
    }

    bool ok = QFile::copy(sourcePath, destPath);
    QString info;
    if(ok == true)
        info = "로고파일 복사를 성공했습니다.";
    else
        info = "로고파일 복사를 실패했습니다.";
    CInfomationDialog dlg(info);
    dlg.exec();
    if(ok == true)
    {
        system("mon restart view");
    }
}

void UsbMenuDialog::on_Logo_remove_clicked()
{
    QString destPath = "/data/.logo/logo.png";

    if (QFile::exists(destPath)) {
        QFile::remove(destPath);
        system("mon restart view");
    }
}
