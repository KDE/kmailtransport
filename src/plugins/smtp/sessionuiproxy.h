/*
  SPDX-FileCopyrightText: 2017 Daniel Vrátil <dvratil@kde.org>

  SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <KIO/SslUi>
#include <KSMTP/SessionUiProxy>
#include <KSslErrorUiData>

class SmtpSessionUiProxy : public KSmtp::SessionUiProxy
{
public:
    [[nodiscard]] bool ignoreSslError(const QString &hostName, const QSslConfiguration &configuration, const QList<QSslError> &errors) override
    {
        return KIO::SslUi::askIgnoreSslErrors(KSslErrorUiData(hostName, configuration, errors), KIO::SslUi::RecallAndStoreRules);
    }
};
