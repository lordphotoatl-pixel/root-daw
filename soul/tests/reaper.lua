-- Run by REAPER as it starts: puts the song on a track, Soul behind it, and plays. See reaper.ps1.
local out = io.open(os.getenv('SOUL_RESULT'), 'w')
local function say(...) out:write(table.concat({...}, ' '), '\n') out:flush() end
local function device(what) local ok, value = reaper.GetAudioDeviceInfo(what, '') return ok and value or 'none' end
local function main()
  say('version', reaper.GetAppVersion()) say('audio', device('MODE'), device('SRATE'), device('BSIZE'))
  reaper.InsertTrackAtIndex(0, false)
  local track = reaper.GetTrack(0, 0)
  reaper.GetSetMediaTrackInfo_String(track, 'P_NAME', 'Lead', true) reaper.SetOnlyTrackSelected(track) reaper.SetEditCurPos(0, false, false)
  reaper.InsertMedia(os.getenv('SOUL_SONG'), 0)
  local fx = reaper.TrackFX_AddByName(track, 'Soul', false, -1)
  local _, name = reaper.TrackFX_GetFXName(track, fx, '')
  say('plugin', fx, name) if fx < 0 then say('done') return end
  reaper.TrackFX_Show(track, fx, 3)
  local start = reaper.time_precise()
  local function later()
    local at = reaper.time_precise() - start
    if at > 3 and reaper.GetPlayState() == 0 and reaper.GetPlayPosition() == 0 then reaper.SetEditCurPos(0, false, false) reaper.OnPlayButton() end
    if at > 5 and not said then said = true say('playing', reaper.GetPlayState(), reaper.GetPlayPosition()) end
    if at > 7 and not shut then shut = true reaper.TrackFX_Show(track, fx, 2) reaper.TrackFX_Show(track, fx, 3) say('window closed and opened') end
    if at > 16 then reaper.OnStopButton() reaper.TrackFX_Delete(track, fx) say('removed', reaper.TrackFX_GetCount(track)) say('done') return end
    reaper.defer(later)
  end
  later()
end
local ok, wrong = pcall(main)
if not ok then say('failed', wrong) say('done') end
