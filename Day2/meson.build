project('main', 'c',
        version : '1.0.0'
)

glib = dependency('glib-2.0')
gio = dependency('gio-2.0')

executable('main',
           ['main.c'],
           dependencies : [glib, gio],
           install : false
)
