# bscene — fish task weather hooks
# Install at ~/.config/fish/conf.d/bscene.fish

if status is-interactive
    function bscene_track_skip --argument-names cmd
        set -l first (string split ' ' -- $cmd)[1]
        if test -z "$first"
            return 0
        end
        set -l name (basename -- $first)
        contains -- $name nvim vim emacs hx helix bamp ssh fish bash zsh tmux screen less more man top btop htop yazi bfm bscene
    end

    function bscene_preexec --on-event fish_preexec
        set -l cmd $argv[1]
        if test -z "$cmd"
            return
        end
        if bscene_track_skip -- $cmd
            return
        end
        command bscene task begin -- "$cmd" >/dev/null 2>&1
    end

    function bscene_postexec --on-event fish_postexec
        set -l code $status
        set -l cmd $argv[1]
        if test -z "$cmd"
            return
        end
        if bscene_track_skip -- $cmd
            return
        end
        command bscene task end --code $code -- "$cmd" >/dev/null 2>&1
    end
end
