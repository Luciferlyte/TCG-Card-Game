.section .rdata,"a"
.balign 16
.global game_start,game_end
game_start:
.incbin "game.html"
game_end:
.section .note.GNU-stack,"",@progbits
