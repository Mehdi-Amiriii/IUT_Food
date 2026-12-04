#include "checkoutdialog.h"
#include "ui_checkoutdialog.h"
#include "databasehandler.h"
#include "shoppingcart.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>

CheckoutDialog::CheckoutDialog(ShoppingCart *cart, int userId, DataBaseHandler *dbHandler,
                               QWidget *parent)
    : QDialog(parent), ui(new Ui::CheckoutDialog), m_dbHandler(dbHandler), m_userId(userId)
{
    ui->setupUi(this);

    // Persian captions for the standard buttons.
    if (auto *okButton = ui->buttonBox->button(QDialogButtonBox::Ok))
        okButton->setText(QStringLiteral("پرداخت و ثبت سفارش"));
    if (auto *cancelButton = ui->buttonBox->button(QDialogButtonBox::Cancel))
        cancelButton->setText(QStringLiteral("انصراف"));

    m_baseTotal = cart->getTotalPrice();
    const auto &items = cart->getItems();
    for (const CartItem &cartItem : items) {
        ui->summaryListWidget->addItem(
            QStringLiteral("%1 ×%2 — %3 تومان")
                .arg(cartItem.foodData.value(QLatin1String("name")).toString())
                .arg(cartItem.quantity)
                .arg(cartItem.foodData.value(QLatin1String("price")).toDouble() *
                     cartItem.quantity));
    }

    connect(ui->applyCouponButton, &QPushButton::clicked, this, &CheckoutDialog::onApplyCoupon);
    connect(ui->paymentCombo, &QComboBox::currentIndexChanged, this,
            &CheckoutDialog::refreshTotals);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    // v2.11: optional pickup-slot reservation.  The picker is clamped to
    // the same window the server enforces (30 minutes .. 7 days ahead),
    // so a valid choice here is never rejected on the wire.
    auto *scheduleRow = new QHBoxLayout;
    m_scheduleCheck = new QCheckBox(QStringLiteral("رزرو برای زمان دیگر"), this);
    m_scheduleCheck->setCursor(Qt::PointingHandCursor);
    m_scheduleEdit = new QDateTimeEdit(this);
    m_scheduleEdit->setCalendarPopup(true);
    m_scheduleEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd HH:mm"));
    m_scheduleEdit->setEnabled(false);
    m_scheduleEdit->setMinimumDateTime(QDateTime::currentDateTime().addSecs(30 * 60));
    m_scheduleEdit->setMaximumDateTime(QDateTime::currentDateTime().addDays(7));
    m_scheduleEdit->setDateTime(QDateTime::currentDateTime().addSecs(2 * 60 * 60));
    scheduleRow->addWidget(m_scheduleCheck);
    scheduleRow->addWidget(m_scheduleEdit, 1);
    // buttonBox is the last child of verticalLayout, so inserting the
    // schedule row at its index parks the row right above the buttons.
    auto *vertical = static_cast<QVBoxLayout *>(ui->verticalLayout);
    vertical->insertLayout(vertical->indexOf(ui->buttonBox), scheduleRow);
    connect(m_scheduleCheck, &QCheckBox::toggled, this, &CheckoutDialog::onScheduleToggled);

    refreshTotals();
}

CheckoutDialog::~CheckoutDialog()
{
    delete ui;
}

QString CheckoutDialog::paymentMethod() const
{
    return (ui->paymentCombo->currentIndex() == 1) ? QStringLiteral("wallet")
                                                   : QStringLiteral("cash");
}

QString CheckoutDialog::scheduledForIso() const
{
    if (!m_scheduleCheck || !m_scheduleCheck->isChecked())
        return QString();
    return m_scheduleEdit->dateTime().toString(QStringLiteral("yyyy-MM-ddTHH:mm"));
}

void CheckoutDialog::onScheduleToggled(bool checked)
{
    m_scheduleEdit->setEnabled(checked);
    if (checked)
        m_scheduleEdit->setFocus();
}

double CheckoutDialog::finalTotal() const
{
    return m_baseTotal - m_discount;
}

void CheckoutDialog::onApplyCoupon()
{
    const QString code = ui->couponEdit->text().trimmed();
    if (code.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("کد تخفیف"),
                                 QStringLiteral("ابتدا یک کد تخفیف وارد کنید."));
        return;
    }
    if (code.size() > 64) {
        QMessageBox::warning(this, QStringLiteral("کد تخفیف"),
                             QStringLiteral("طول کد تخفیف بیش از حد مجاز است."));
        return;
    }

    // The local database is only a cache. The server validates and consumes
    // the coupon in the same transaction that creates the order.
    m_discount = 0.0;
    m_couponId = -1;
    m_couponCode = code.toUpper();
    ui->couponEdit->setEnabled(false);
    ui->applyCouponButton->setEnabled(false);
    refreshTotals();

    QMessageBox::information(
        this, QStringLiteral("کد تخفیف"),
        QStringLiteral(
            "کد تخفیف همراه سفارش به سرور ارسال می‌شود؛ "
            "اعمال آن به تأیید سرور بستگی دارد."));
}

void CheckoutDialog::refreshTotals()
{
    const bool wallet = (paymentMethod() == QLatin1String("wallet"));

    if (!m_couponCode.isEmpty())
        ui->discountLabel->setText(
            QStringLiteral(
                "کد تخفیف %1 پس از بررسی سرور اعمال می‌شود.")
                .arg(m_couponCode));
    ui->discountLabel->setVisible(!m_couponCode.isEmpty());

    ui->walletBalanceLabel->setText(QStringLiteral(
        "موجودی نهایی کیف پول در سرور بررسی می‌شود."));
    ui->walletBalanceLabel->setVisible(wallet);

    ui->finalPriceLabel->setText(
        QStringLiteral("مبلغ پایه: %1 تومان (تخفیف احتمالی پس از بررسی سرور)")
            .arg(QString::number(m_baseTotal, 'f', 0)));

    // This balance is only a local display/cache. The server checks the
    // authoritative balance during the atomic checkout transaction.
    ui->walletBalanceLabel->setStyleSheet(
        QStringLiteral("color: %1; font-size: 12px;")
            .arg(wallet ? QStringLiteral("#1e9e5b") : QStringLiteral("#888888")));
    if (auto *okButton = ui->buttonBox->button(QDialogButtonBox::Ok)) {
        okButton->setEnabled(true);
        okButton->setToolTip(QStringLiteral(
            "موجودی نهایی هنگام ثبت سفارش در سرور بررسی می‌شود."));
    }
}
