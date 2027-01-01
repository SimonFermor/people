

  <style>
    @media print {
      /* 1. Override Bootstrap 4's A3 page size default */
      @page {
        size: letter portrait;
        margin: 0.5in;
      }

      /* 2. Override Bootstrap 4's 992px min-width on BOTH body and .container */
      html, body, .container {
        width: 100% !important;
        max-width: 100% !important;
        min-width: 0 !important;
        padding: 0 !important;
        margin: 0 !important;
      }

      /* 3. Constrain your custom div_table */
      .div_table {
        width: 100% !important;
        max-width: 100% !important;
        table-layout: fixed !important;
      }

      .div_table_cell {
        width: 33.33% !important;
        word-wrap: break-word;
        overflow-wrap: break-word;
      }
    }
  </style>

<body>