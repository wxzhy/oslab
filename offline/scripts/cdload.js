// + cdplay.css 需要在 cdplay.js 的前面
//   - 设定 border-box
//
// + cdplay.css 需要在 library.css 的前面
//   - cdplay.js 加载缺省的 prism.css 
//   - cdplay.css 中 prism.css 覆盖缺省值

function cdload(end)
{
    let cdnBase;
    cdnBase = "/cdn";
    cdnBase = "https://cdn.staticfile.net";
    cdnBase = "https://cdn.bootcdn.net/ajax/libs";
    cdnBase = "https://cdnjs.cloudflare.com/ajax/libs";

    let libs = [
        'sprintf/1.1.2/sprintf.min.js',

        'async/3.2.5/async.min.js',
        'downloadjs/1.4.8/download.min.js',
        'font-awesome/4.5.0/css/font-awesome.min.css',
        'FileSaver.js/1.3.3/FileSaver.min.js',
        'jszip/3.1.4/jszip.min.js',
        'jszip-utils/0.0.2/jszip-utils.min.js',
        'marked/3.0.1/marked.min.js',

        'prism/1.5.0/prism.min.js',
        'prism/1.5.0/themes/prism-twilight.min.css',
        'prism/1.5.0/components/prism-nasm.min.js',
        'prism/1.5.0/components/prism-bash.min.js',
        'prism/1.5.0/components/prism-c.min.js',
        'prism/1.5.0/components/prism-java.min.js',
        'prism/1.5.0/components/prism-python.min.js',
        'prism/1.5.0/components/prism-sql.min.js',

        'tippy.js/3.4.1/tippy.min.js', 
        'tippy.js/3.4.1/tippy.css'
    ];

    function log(msg)
    {
        if (false)
            console.log(msg);
    }

    function loadCss(path, end)
    {
        let link = document.createElement('link');
        link.rel = 'stylesheet';
        link.type = 'text/css';
        link.href = path;
        link.onload = end;
        document.head.appendChild(link);
    }

    function loadJs(path, end)
    {
        let script = document.createElement('script');
        script.type = 'text/javascript';
        script.src = path;
        script.onload = end;
        document.head.appendChild(script);
    }

    function loadFile(path, end)
    {
        if (path.endsWith('.css')) {
            loadCss(path, end);
            return;
        }

        if (path.endsWith('.js')) {
            loadJs(path, end);
            return;
        }

        alert(`Invalid suffix: ${path}`);
    }

    function loadFiles(paths, end)
    {
        let count = paths.length;
        let index = 0;

        function next()
        {
            if (index == count) {
                log('load complete');
                end();
                return;
            }

            let path = paths[index];
            loadFile(path, function() {
                log('load', path);
                index++;
                next();
            });
        }

        next();
    }

    let paths = libs.map((lib) => cdnBase + '/' + lib);
    paths.push('/scripts/cdplay.css');
    paths.push('/scripts/cdplay.js');

    loadFiles(paths, function() {
        end();
    });
}
