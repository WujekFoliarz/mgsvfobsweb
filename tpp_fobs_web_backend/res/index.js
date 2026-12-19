const RankTetureUvs = {
    fob: [
        { x: 3, y: 6 },
        { x: 2, y: 6 },
        { x: 1, y: 6 },
        { x: 0, y: 6 },
        { x: 7, y: 5 },
        { x: 6, y: 5 },
        { x: 5, y: 5 },
        { x: 4, y: 5 },
        { x: 3, y: 5 },
        { x: 2, y: 5 },
        { x: 1, y: 5 },
        { x: 0, y: 5 },
    ],
    league: [
        { x: 4, y: 3 },
        { x: 3, y: 3 },
        { x: 2, y: 3 },
        { x: 1, y: 3 },
        { x: 0, y: 3 },
        { x: 7, y: 2 },
        { x: 6, y: 2 },
        { x: 5, y: 2 },
        { x: 4, y: 2 },
        { x: 3, y: 2 },
        { x: 2, y: 2 },
        { x: 1, y: 2 },
        { x: 0, y: 2 },
        { x: 7, y: 1 },
        { x: 6, y: 1 },
        { x: 5, y: 1 },
        { x: 4, y: 1 },
        { x: 3, y: 1 },
        { x: 2, y: 1 },
        { x: 1, y: 1 },
        { x: 0, y: 1 },
        { x: 7, y: 0 },
        { x: 6, y: 0 },
        { x: 5, y: 0 },
        { x: 4, y: 0 },
        { x: 3, y: 0 },
        { x: 2, y: 0 },
        { x: 1, y: 0 },
        { x: 0, y: 0 },
    ]
}

const API_BASE_URL = window.location.origin;

async function getAuthenticatedSteamId() {
    const response = await fetch(`${API_BASE_URL}/auth/session`);
    if (!response.ok) {
        return null;
    }

    const session = await response.json();
    return /^\d{17}$/.test(session.steamId) ? session.steamId : null;
}

async function getSelfInfo() {
    const response = await fetch(`${API_BASE_URL}/me`, { credentials: "include" });
    if (!response.ok) {
        throw new Error(`Self info request failed with HTTP ${response.status}`);
    }

    const responseText = await response.text();
    const normalizedResponse = responseText.replace(/("SteamId"\s*:\s*)(\d+)/g, '$1"$2"');
    return JSON.parse(normalizedResponse);
}

const setRankIcon = (element, league, grade) => {
    const uv = league ? RankTetureUvs.league[grade] : RankTetureUvs.fob[grade]
    if (!uv) {
        element.style.backgroundImage = "none";
        return;
    }

    element.style.transform = 'scale(1.0)'
    element.style.backgroundSize = "914.2857% 1066.6667%";
    element.style.backgroundPosition =
        `${((128 * uv.x + 8) / 912) * 100}% ${((64 * uv.y + 8) / 464) * 100}%`;
}

function setInputFilter(textbox, inputFilter) {
    [
        "input",
        "keydown",
        "keyup",
        "mousedown",
        "mouseup",
        "select",
        "contextmenu",
        "drop",
        "focusout"
    ].forEach((event) => {
        textbox.addEventListener(event, function () {
            if (inputFilter(this.value)) {
                this.dataset.oldValue = this.value;
                this.dataset.oldSelectionStart = String(this.selectionStart);
                this.dataset.oldSelectionEnd = String(this.selectionEnd);
            } else if (Object.prototype.hasOwnProperty.call(this.dataset, "oldValue")) {
                this.value = this.dataset.oldValue;

                const oldSelectionStart = Number(this.dataset.oldSelectionStart);
                const oldSelectionEnd = Number(this.dataset.oldSelectionEnd);

                if (Number.isFinite(oldSelectionStart) &&
                    Number.isFinite(oldSelectionEnd)) {
                    this.setSelectionRange(oldSelectionStart, oldSelectionEnd);
                }
            } else {
                this.value = "";
            }
        });
    });
}

const FobState = {
    OK: "OK",
    ALREADY_SNEAK: "ALREADY_SNEAK",
    BLOCKADE: "BLOCKADE",
    UNKNOWN: "UNKNOWN"
};

function setFobPlayerStatus(player, status) {
    player.dataset.fobStatus = status;
    player.classList.toggle("active-sneak", status === FobState.ALREADY_SNEAK);
    player.classList.toggle("blockade", status === FobState.BLOCKADE);
}

function AddFobPlayer(name, steamId, avatarUrl, konamiId, rank, wins, points, state) {
    const fobBrowser = document.querySelector(".fob-browser");
    if (!fobBrowser) return;

    const line = document.createElement("hr");
    line.classList.add("idroid-line");

    const player = document.createElement("div");
    player.classList.add("fob-player");
    player.dataset.steamId = steamId;
    player.dataset.avatarUrl = avatarUrl;
    player.dataset.konamiId = String(konamiId);
    if (state) {
        setFobPlayerStatus(player, state);
    }

    const info = document.createElement("div");
    info.className = "fob-player-info";

    const rankElement = document.createElement("div");
    rankElement.className = "fob-player-rank";
    setRankIcon(rankElement, false, rank)

    const nameElement = document.createElement("h3");
    nameElement.className = "fob-player-name";
    nameElement.textContent = name;

    info.append(rankElement, nameElement);

    const stats = document.createElement("div");
    stats.className = "fob-player-stats";

    const winsElement = document.createElement("h3");
    winsElement.className = "fob-player-wins";
    winsElement.textContent = wins;

    const pointsElement = document.createElement("h3");
    pointsElement.className = "fob-player-points";
    pointsElement.textContent = points;

    stats.append(winsElement, pointsElement);
    player.append(info, stats);
    fobBrowser.append(line, player);
    updateFobBrowserScroll(fobBrowser);
}

function updateFobBrowserScroll(fobBrowser) {
    if (!fobBrowser) return;

    const players = fobBrowser.querySelectorAll(":scope > .fob-player");
    const shouldScroll = players.length > 10;

    fobBrowser.classList.toggle("is-scrollable", shouldScroll);
    if (!shouldScroll) {
        fobBrowser.style.removeProperty("max-height");
        return;
    }

    if (!fobBrowser.getClientRects().length) {
        fobBrowser.style.removeProperty("max-height");
        return;
    }

    fobBrowser.style.maxHeight = "none";
    const browserTop = fobBrowser.getBoundingClientRect().top;
    const eleventhPlayerTop = players[10].getBoundingClientRect().top;
    fobBrowser.style.maxHeight =
        `${eleventhPlayerTop - browserTop + fobBrowser.scrollTop}px`;
}

document.addEventListener("DOMContentLoaded", () => {
    let selectedPlayer = null;

    const tabs = document.querySelectorAll(".tab");
    const panels = document.querySelectorAll("section.tab-panel");
    const tabSelection = document.querySelector(".idroid-tab-selection");
    const backButtons = document.querySelectorAll(".back-to-tabs");
    const fobDetails = document.querySelector(".fob-details");
    const fobBrowser = document.querySelector(".fob-browser");
    const loadingOverlay = document.querySelector(".loading-overlay");
    const blockadePromptOverlay = document.querySelector(".blockade-prompt-overlay");
    const blockadePromptMessage = document.querySelector(".blockade-prompt-message");
    const blockadePromptSquares = document.querySelector(".blockade-prompt-squares");
    const pageContent = document.querySelector(".main");
    let blockadePromptLoading = false;
    let blockadePromptPreviousFocus = null;

    updateFobBrowserScroll(fobBrowser);
    window.addEventListener("resize", () => updateFobBrowserScroll(fobBrowser));

    function dismissBlockadePrompt() {
        if (blockadePromptLoading || blockadePromptOverlay.hidden) return;

        blockadePromptOverlay.hidden = true;
        pageContent.inert = false;
        pageContent.removeAttribute("aria-busy");
        if (blockadePromptPreviousFocus?.isConnected) {
            blockadePromptPreviousFocus.focus();
        }
        blockadePromptPreviousFocus = null;
    }

    function startBlockadePrompt(message = "Connecting to server...") {
        if (blockadePromptLoading) {
            throw new Error("The FOB blockade prompt is already loading");
        }
        if (blockadePromptOverlay.hidden) {
            blockadePromptPreviousFocus = document.activeElement;
        }

        blockadePromptLoading = true;
        blockadePromptOverlay.classList.remove("is-complete");
        blockadePromptMessage.textContent = message;
        blockadePromptSquares.hidden = false;
        blockadePromptOverlay.hidden = false;
        pageContent.inert = true;
        pageContent.setAttribute("aria-busy", "true");
        blockadePromptOverlay.focus();
    }

    function completeBlockadePrompt(message = "") {
        if (!blockadePromptLoading) {
            throw new Error("The prompt is not loading");
        }

        blockadePromptLoading = false;
        blockadePromptSquares.hidden = true;
        blockadePromptMessage.textContent = message;
        blockadePromptOverlay.classList.add("is-complete");
    }

    function updateBlockadePrompt(message) {
        if (!blockadePromptLoading) {
            throw new Error("The FOB blockade prompt is not loading");
        }

        blockadePromptMessage.textContent = message;
    }

    blockadePromptOverlay.addEventListener("click", dismissBlockadePrompt);
    blockadePromptOverlay.addEventListener("keydown", (event) => {
        if (event.key === "Escape") {
            dismissBlockadePrompt();
        }
    });
    window.fobBlockadePrompt = Object.freeze({
        start: startBlockadePrompt,
        update: updateBlockadePrompt,
        complete: completeBlockadePrompt
    });

    let activeLoadingTasks = 0;

    async function withLoading(task) {
        activeLoadingTasks += 1;
        loadingOverlay.hidden = false;
        pageContent.inert = true;
        pageContent.setAttribute("aria-busy", "true");

        try {
            return await task();
        } finally {
            activeLoadingTasks -= 1;
            if (activeLoadingTasks === 0) {
                loadingOverlay.hidden = true;
                pageContent.inert = false;
                pageContent.removeAttribute("aria-busy");
            }
        }
    }

    const profile = document.querySelector(".steam-profile");
    const profilePicture = document.querySelector(".profile-picture");
    const loader = profile.querySelector(".profile-picture-loader");
    const playerName = fobDetails.querySelector(".player-name");
    const fobCategories = document.querySelector(".fob-categories");
    let fobPlayersLoaded = false;
    const gradeBounds = {
        min: 0,
        max: RankTetureUvs.fob.length - 1
    };

    async function loadFobPlayers() {
        await withLoading(async () => {
            const query = new URLSearchParams({
                playerCount: "10",
                minSneakGrade: String(gradeBounds.min),
                maxSneakGrade: String(gradeBounds.max)
            });
            const response = await fetch(`${API_BASE_URL}/random-pickup?${query}`, {
                credentials: "include"
            });

            if (response.status == 429) {
                startBlockadePrompt();
                completeBlockadePrompt("You're being rate limited\nPlease wait and slow down.");
            }
            if (!response.ok) {
                throw new Error(`FOB request failed with HTTP ${response.status}`);
            }

            const responseText = await response.text();
            const payload = JSON.parse(
                responseText.replace(/("SteamId"\s*:\s*)(\d+)/g, '$1"$2"')
            );
            if (payload?.Result !== "OK" || !Array.isArray(payload.Players)) {
                throw new Error("FOB response has an unexpected format");
            }

            const players = payload.Players.map((player, index) => {
                if (!player || !Number.isFinite(player.SneakGrade) ||
                    !Number.isFinite(player.Win) ||
                    !Number.isFinite(player.KonamiId) ||
                    !Number.isFinite(player.EspionagePoints) ||
                    (typeof player.SteamId !== "string" && typeof player.SteamId !== "number")) {
                    throw new Error(`FOB response contains invalid player data at index ${index}`);
                }

                return player;
            });

            fobBrowser.querySelectorAll(":scope > .fob-player, :scope > .idroid-line")
                .forEach((element) => element.remove());
            players.forEach((player) => {
                AddFobPlayer(
                    player.SteamName,
                    String(player.SteamId),
                    typeof player.AvatarUrl === "string" ? player.AvatarUrl : "",
                    player.KonamiId,
                    player.SneakGrade,
                    player.Win,
                    player.EspionagePoints,
                    player.FobStatus
                );
            });
            fobPlayersLoaded = true;
        });
    }

    function refreshFobPlayers() {
        loadFobPlayers().catch((error) => {
            console.error("Failed to load FOB players", error);
        });
    }

    async function requestFobStatus(steamId) {
        const query = new URLSearchParams({ id: steamId });
        const response = await fetch(
            `${API_BASE_URL}/get-fob-status-from-steam-id?${query}`,
            { credentials: "include" }
        );

        if (response.status == 429) {
            startBlockadePrompt();
            completeBlockadePrompt("You're being rate limited\nPlease wait and slow down.");
        }

        if (!response.ok) {
            throw new Error(`FOB status request failed with HTTP ${response.status}`);
        }

        const responseText = (await response.text()).trim();
        let responseValue = responseText;
        try {
            responseValue = JSON.parse(responseText);
        } catch {
            responseValue = responseText;
        }

        if (typeof responseValue !== "string") {
            return FobState.UNKNOWN;
        }

        const status = responseValue.trim();
        return Object.values(FobState).includes(status) ? status : FobState.UNKNOWN;
    }

    async function handleFobSelection(player) {
        if (blockadePromptLoading) return;

        const steamId = player.dataset.steamId;
        startBlockadePrompt("Checking FOB status...");

        let status;
        try {
            status = await requestFobStatus(steamId);
        } catch (error) {
            console.error("Failed to get FOB status", error);
            status = FobState.UNKNOWN;
        }

        setFobPlayerStatus(player, status);

        if (status === FobState.ALREADY_SNEAK) {
            completeBlockadePrompt("Another player is already infiltrating.");
            return;
        }
        if (status === FobState.BLOCKADE) {
            completeBlockadePrompt("This FOB is blockaded.");
            return;
        }
        if (status !== FobState.OK) {
            completeBlockadePrompt("Unable to determine FOB status.");
            return;
        }

        const targetKonamiId = player.dataset.konamiId;
        if (!/^\d+$/.test(targetKonamiId)) {
            completeBlockadePrompt("This FOB is missing a valid Konami ID.");
            return;
        }

        updateBlockadePrompt("Opening wormhole...");
        const query = new URLSearchParams({ targetKonamiId });
        try {
            const response = await fetch(`${API_BASE_URL}/open-wormhole?${query}`);
            if (response.status === 200) {
                completeBlockadePrompt("Wormhole has opened.");
                return;
            }
            else if (response.status === 401) {
                completeBlockadePrompt("Sign in with Steam in Settings first.");
                return;
            }
            else if (response.status == 429) {
                completeBlockadePrompt("You're being rate limited\nPlease wait and slow down.");
                return;
            }

            console.error(`Open-wormhole request failed with HTTP ${response.status}`);
            completeBlockadePrompt(`Failed to open wormhole (HTTP ${response.status}).`);
        } catch (error) {
            console.error("Failed to open wormhole", error);
            completeBlockadePrompt("Could not open the wormhole. Check the server connection.");
        }
    }

    const gradeDropdowns = Array.from(document.querySelectorAll(".fob-grade-dropdown"));
    function closeGradeDropdowns() {
        gradeDropdowns.forEach((dropdown) => {
            dropdown.querySelector(".fob-grade-menu").hidden = true;
            dropdown.querySelector(".fob-grade-trigger").setAttribute("aria-expanded", "false");
        });
    }

    function updateGradeDropdowns() {
        gradeDropdowns.forEach((dropdown) => {
            const bound = dropdown.dataset.gradeBound;
            const selectedGrade = gradeBounds[bound];
            const boundLabel = bound === "min" ? "Minimum" : "Maximum";
            dropdown.querySelector(".fob-grade-trigger").setAttribute(
                "aria-label",
                `${boundLabel} FOB grade: ${selectedGrade}`
            );
            setRankIcon(dropdown.querySelector(".fob-grade-icon"), false, selectedGrade);

            dropdown.querySelectorAll(".fob-grade-option").forEach((option) => {
                const grade = Number(option.dataset.grade);
                option.disabled = bound === "min"
                    ? grade > gradeBounds.max
                    : grade < gradeBounds.min;
                option.setAttribute("aria-pressed", String(grade === selectedGrade));
            });
        });
    }

    gradeDropdowns.forEach((dropdown) => {
        const bound = dropdown.dataset.gradeBound;
        const trigger = dropdown.querySelector(".fob-grade-trigger");
        const menu = dropdown.querySelector(".fob-grade-menu");

        RankTetureUvs.fob.forEach((_, grade) => {
            const option = document.createElement("button");
            option.className = "fob-grade-option";
            option.type = "button";
            option.dataset.grade = String(grade);
            option.setAttribute("aria-label", `Grade ${grade}`);

            const icon = document.createElement("span");
            icon.className = "fob-grade-icon";
            icon.setAttribute("aria-hidden", "true");
            setRankIcon(icon, false, grade);
            option.append(icon);
            menu.append(option);
        });

        trigger.addEventListener("click", () => {
            const shouldOpen = menu.hidden;
            closeGradeDropdowns();
            menu.hidden = !shouldOpen;
            trigger.setAttribute("aria-expanded", String(shouldOpen));
        });

        menu.addEventListener("click", (event) => {
            const option = event.target.closest(".fob-grade-option");
            if (!option || option.disabled) return;

            gradeBounds[bound] = Number(option.dataset.grade);
            updateGradeDropdowns();
            closeGradeDropdowns();
            refreshFobPlayers();
        });
    });

    updateGradeDropdowns();
    document.addEventListener("click", (event) => {
        if (!event.target.closest(".fob-grade-dropdown")) {
            closeGradeDropdowns();
        }
    });
    document.addEventListener("keydown", (event) => {
        if (event.key === "Escape") {
            closeGradeDropdowns();
        }
    });

    let selectedCategory = "";
    fobCategories.addEventListener("click", (event) => {
        const category = event.target.closest(".fob-category");
        if (!category) return;

        fobCategories.querySelectorAll(".fob-category.is-selected").forEach((selected) => {
            selected.classList.remove("is-selected");
        });

        category.classList.add("is-selected")
        selectedCategory = category.id;
        refreshFobPlayers();
    });

    fobBrowser.addEventListener("click", (event) => {
        const player = event.target.closest(".fob-player");
        if (!player) return;

        fobBrowser.querySelectorAll(".fob-player.is-selected").forEach((selected) => {
            selected.classList.remove("is-selected");
        });

        player.classList.add("is-selected");
        handleFobSelection(player);
    });

    function setProfilePicture(avatarUrl) {
        profile.setAttribute("aria-busy", "true");
        profilePicture.hidden = true;
        loader.hidden = false;

        profilePicture.onload = () => {
            loader.hidden = true;
            profilePicture.hidden = false;
            profile.setAttribute("aria-busy", "false");
        };

        profilePicture.onerror = () => {
            loader.hidden = true;
            profilePicture.hidden = false;
            profile.setAttribute("aria-busy", "false");
            profilePicture.onerror = null;
            profilePicture.src = "assets/images/steam_default_pfp.webp";
        };

        profilePicture.src = avatarUrl || "assets/images/steam_default_pfp.webp";
    }

    function getSteamAvatarUrl(avatarUrl) {
        if (typeof avatarUrl !== "string") return "";

        try {
            const url = new URL(avatarUrl);
            const isSteamHost = url.hostname.endsWith(".steamstatic.com") ||
                url.hostname === "steamcdn-a.akamaihd.net" ||
                url.hostname === "media.steampowered.com";
            return url.protocol === "https:" && isSteamHost ? url.href : "";
        } catch {
            return "";
        }
    }

    function setName(name) {
        playerName.textContent = name;
    }

    let currentlyHoveredOverPlayer = null;
    document.querySelector(".fob-browser").addEventListener("mouseover", (event) => {
        const row = event.target.closest(".fob-player");
        if (!row) return;
        if (row.dataset.steamId == currentlyHoveredOverPlayer) return;

        selectedPlayer = {
            steamId: row.dataset.steamId,
            name: row.querySelector(".fob-player-name").textContent.trim()
        };

        const avatarUrl = getSteamAvatarUrl(row.dataset.avatarUrl);
        setProfilePicture(avatarUrl);
        setName(selectedPlayer.name);

        fobBrowser.querySelectorAll(".fob-player.hover").forEach((selected) => {
            selected.classList.remove("hover");
        });

        row.classList.add("hover");
        currentlyHoveredOverPlayer = selectedPlayer.steamId;
    });

    const setSelectedTab = (selectedTab) => {
        tabs.forEach((tab) => {
            const isSelected = tab === selectedTab;
            tab.classList.toggle("is-selected", isSelected);
            tab.setAttribute("aria-pressed", String(isSelected));
        });
    };

    const isPanelOpen = () => Array.from(panels).some((panel) => !panel.hidden);

    tabs.forEach((tab) => {
        tab.addEventListener("mouseenter", () => {
            if (isPanelOpen()) {
                return;
            }
            setSelectedTab(tab);
        });

        tab.addEventListener("click", () => {
            if (isPanelOpen()) {
                return;
            }

            const panelId = tab.getAttribute("aria-controls");
            setSelectedTab(tab);

            panels.forEach((panel) => {
                panel.hidden = panel.id !== panelId;
            });
            if (panelId === "fob-panel") {
                updateFobBrowserScroll(fobBrowser);
                if (!fobPlayersLoaded) {
                    refreshFobPlayers();
                }
            }
            tabSelection.classList.toggle("is-panel-open", Array.from(panels).some((panel) => panel.id === panelId));
        });
    });

    backButtons.forEach((button) => {
        button.addEventListener("click", () => {
            panels.forEach((panel) => {
                panel.hidden = true;
            });
            tabSelection.hidden = false;
            tabSelection.classList.remove("is-panel-open");
            setSelectedTab(null);
            tabs[0].focus();
        });
    });

    const pointsSlider = document.querySelector("#points-slider");
    const pointsValue = document.querySelector("#points-value");

    pointsSlider.addEventListener("input", () => {
        pointsValue.value = pointsSlider.value;
    });

    const numericIds = [
        document.querySelector("#defender-id"),
        document.querySelector("#intruder-id")
    ];

    numericIds.forEach((input) => {
        if (input) {
            setInputFilter(input, (value) => /^\d*$/.test(value));
        }
    });

    const steamStatus = document.querySelector("#steam-auth-status");
    const steamLoginLink = document.querySelector("#steam-login-link");
    const steamLogoutLink = document.querySelector("#steam-logout-link");
    const selfName = document.querySelector("#self-name");
    const selfProfilePicture = document.querySelector("#self-profile-picture");
    const selfFobStatus = document.querySelector("#self-fob-status");
    const AudioContextClass = window.AudioContext || window.webkitAudioContext;
    let intruderDroidContext = null;
    let intruderDroidBuffer = null;
    let intruderDroidUnlocked = false;
    let intruderDroidPending = false;
    let previousSelfFobStatus;
    let updateVisibleSelfFobStatus = null;

    const loadIntruderDroid = async () => {
        if (intruderDroidBuffer) {
            return;
        }

        const response = await fetch(`${API_BASE_URL}/assets/sounds/intruder_idroid.mp3`);
        if (!response.ok) {
            throw new Error(`Intruder iDroid sound request failed with HTTP ${response.status}`);
        }
        intruderDroidBuffer = await intruderDroidContext.decodeAudioData(await response.arrayBuffer());
    };

    const playIntruderDroid = async () => {
        if (!intruderDroidUnlocked) {
            intruderDroidPending = true;
            return;
        }

        try {
            if (intruderDroidContext.state !== "running") {
                await intruderDroidContext.resume();
            }
            const source = intruderDroidContext.createBufferSource();
            source.buffer = intruderDroidBuffer;
            source.connect(intruderDroidContext.destination);
            source.start();
        } catch (error) {
            console.warn("Unable to play intruder iDroid sound", error);
        }
    };

    const unlockIntruderDroid = async () => {
        if (!AudioContextClass) {
            console.warn("Web Audio is not supported by this browser");
            return;
        }

        try {
            intruderDroidContext ??= new AudioContextClass();
            await intruderDroidContext.resume();
            await loadIntruderDroid();
            intruderDroidUnlocked = true;
            if (intruderDroidPending) {
                intruderDroidPending = false;
                await playIntruderDroid();
            }
        } catch (error) {
            console.warn("Unable to unlock intruder iDroid sound", error);
        }
    };

    document.addEventListener("pointerdown", unlockIntruderDroid);
    document.addEventListener("keydown", unlockIntruderDroid);

    getSelfInfo()
        .then(async (self) => {
            if (self.Result !== "OK") {
                selfName.textContent = "Not signed in";
                selfProfilePicture.hidden = true;
                selfFobStatus.textContent = "UNKNOWN";
                return;
            }

            selfName.textContent = self.Name || "Unknown";
            if (self.ProfilePictureUrl) {
                selfProfilePicture.src = self.ProfilePictureUrl;
                selfProfilePicture.hidden = false;
            } else {
                selfProfilePicture.hidden = true;
            }

            const updateSelfFobStatus = async () => {
                try {
                    const status = await requestFobStatus(String(self.SteamId));
                    if (status == FobState.ALREADY_SNEAK) {
                        selfFobStatus.textContent = "SNEAK IN PROGRESS";
                    }
                    else {
                        selfFobStatus.textContent = status;
                    }
                    selfFobStatus.classList.toggle("is-already-sneak", status === FobState.ALREADY_SNEAK);

                    if (status === FobState.ALREADY_SNEAK && previousSelfFobStatus !== FobState.ALREADY_SNEAK) {
                        playIntruderDroid();
                    }

                    previousSelfFobStatus = status;
                } catch (error) {
                    console.error("Unable to read self FOB status", error);
                    selfFobStatus.textContent = "UNKNOWN";
                    selfFobStatus.classList.remove("is-already-sneak");
                    previousSelfFobStatus = FobState.UNKNOWN;
                }
            };

            updateVisibleSelfFobStatus = updateSelfFobStatus;
            await updateSelfFobStatus();
            setInterval(updateSelfFobStatus, 30 * 1000);
        })
        .catch((error) => {
            console.error("Unable to read self profile", error);
            selfName.textContent = "Unable to load profile";
            selfProfilePicture.hidden = true;
            selfFobStatus.textContent = "UNKNOWN";
        });

    getAuthenticatedSteamId()
        .then((steamId) => {
            if (steamId) {
                steamStatus.textContent = `Signed in as Steam64 ID ${steamId}.`;
                steamLoginLink.hidden = true;
                steamLogoutLink.hidden = false;
            } else {
                steamStatus.textContent = "Not signed in.";
                steamLoginLink.hidden = false;
                steamLogoutLink.hidden = true;
            }
        })
        .catch((error) => {
            console.error("Unable to read Steam session", error);
            steamStatus.textContent = "Unable to check Steam sign-in status.";
            steamLogoutLink.hidden = true;
        });
});
