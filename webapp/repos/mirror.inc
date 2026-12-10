#set($form_action="mirror")
#set($form_title="Spiegeln bestätigen")
<div id="dialog-form-${form_action}" title="$form_title">
<form id="form-${form_action}" method="POST" action="${form_action}-action.vm">
<input type="hidden" id="key" name="key">
#if($params.profile)
<input type="hidden" id="profile" name="profile" value="$!params.profile">
#end
<p><span class="ui-icon ui-icon-alert" style="float: left; margin: 0 7px 20px 0;"></span>
Die ausgewählten Repositorys werden sofort vom Upstream-Repository aktualisiert.</p>
<p>Dieser Vorgang kann je nach Größe des Upstream-Repositories und der Download-Geschwindigkeit mehrere Stunden dauern.</p>
<p id="repoCount"></p>
<p>Bitte bestätigen Sie die Aktion.</p>
</form>
</div>
<script type="text/javascript">
function form_${form_action}_load(o) {
	var rows = grid.getSelectedRows().toSorted();
	var repoids = [];

	for(const r of rows) {
		repoids.push(dataView.getItem(r).id);
	}

	$("#repoCount").text(repoids.length + " Repository"
		+ (repoids.length != 1 ? "s": "")
		+ " ausgewählt.");

	$("input#key").val(o.id);
}

function form_${form_action}_submit() {
        var rows = grid.getSelectedRows().toSorted();
        var repoids = [];

	for(const r of rows) {
		repoids.push(dataView.getItem(r).id);
	}

	$.post("$root/$module/${form_action}-action.vm",
		{ "key[]": repoids })
	.done(function() {
		updateTaskStatus(true);
	})
	.fail(function() {
		alert("POST error");
	});
}
</script>
