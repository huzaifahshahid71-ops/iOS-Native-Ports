/* The start's data screen's words (port/ios/ios_work_screen.m; Android: PrepareActivity.java keeps the same table),
 * in the launcher's 12 languages, in the order of the "menu_language" setting less one (0 English ... 11 Korean). */
#ifndef PORT_START_SCREEN_TEXT_H
#define PORT_START_SCREEN_TEXT_H

enum { kStartTextReady, kStartTextBackup, kStartTextRestore, kStartTextImport, kStartTextNote, kStartTextCount };

static const char* const kStartLangCodes[12] = {"en", "de", "fr", "es", "it", "ja",
                                                "pt", "ru", "pl", "nl", "zh", "ko"};

static const char* const kStartText[12][kStartTextCount] = {
    {"Getting your saves ready...", "Backing up your saves before the update...", "Putting your backup back...",
     "Bringing in your saves from the older Paper Cut...",
     "Paper Cut starts by itself when this is done. Please keep it open."},
    {"Deine Spielstände werden vorbereitet...", "Deine Spielstände werden vor dem Update gesichert...",
     "Deine Sicherung wird zurückgespielt...", "Deine Spielstände aus dem älteren Paper Cut werden übernommen...",
     "Paper Cut startet danach von selbst. Bitte lass es geöffnet."},
    {"Préparation de tes sauvegardes...", "Sauvegarde de tes parties avant la mise à jour...",
     "Restauration de ta copie de sauvegarde...", "Import de tes parties depuis l'ancien Paper Cut...",
     "Paper Cut démarre tout seul ensuite. Garde-le ouvert."},
    {"Preparando tus partidas...", "Haciendo una copia de tus partidas antes de la actualización...",
     "Restaurando tu copia de seguridad...", "Trayendo tus partidas del Paper Cut anterior...",
     "Paper Cut se abrirá solo al terminar. Déjalo abierto."},
    {"Preparazione dei salvataggi...", "Backup dei tuoi salvataggi prima dell'aggiornamento...",
     "Ripristino del tuo backup...", "Importazione dei salvataggi dal vecchio Paper Cut...",
     "Paper Cut si avvia da solo al termine. Tienilo aperto."},
    {"セーブデータを準備しています…", "アップデートの前にセーブデータをバックアップしています…",
     "バックアップを元に戻しています…", "以前の Paper Cut からセーブデータを移しています…",
     "終わると Paper Cut が自動で始まります。開いたままにしてください。"},
    {"Preparando seus saves...", "Fazendo backup dos seus saves antes da atualização...",
     "Restaurando seu backup...", "Trazendo seus saves do Paper Cut antigo...",
     "O Paper Cut abre sozinho quando terminar. Deixe-o aberto."},
    {"Готовим ваши сохранения...", "Делаем резервную копию сохранений перед обновлением...",
     "Восстанавливаем резервную копию...", "Переносим сохранения из старого Paper Cut...",
     "Paper Cut запустится сам, когда всё будет готово. Не закрывайте его."},
    {"Przygotowywanie zapisów...", "Tworzenie kopii zapasowej zapisów przed aktualizacją...",
     "Przywracanie kopii zapasowej...", "Przenoszenie zapisów ze starszego Paper Cut...",
     "Paper Cut uruchomi się sam po zakończeniu. Nie zamykaj go."},
    {"Je opslagbestanden worden klaargezet...", "Je opslagbestanden worden geback-upt vóór de update...",
     "Je back-up wordt teruggezet...", "Je opslagbestanden uit de oudere Paper Cut worden overgezet...",
     "Paper Cut start vanzelf als dit klaar is. Laat het open."},
    {"正在准备你的存档…", "正在更新前备份你的存档…", "正在恢复你的备份…", "正在从旧版 Paper Cut 导入存档…",
     "完成后 Paper Cut 会自动启动，请不要关闭。"},
    {"세이브 데이터를 준비하는 중…", "업데이트 전에 세이브 데이터를 백업하는 중…", "백업을 되돌리는 중…",
     "이전 Paper Cut에서 세이브 데이터를 가져오는 중…", "끝나면 Paper Cut이 자동으로 시작됩니다. 닫지 말아 주세요."},
};

#endif
